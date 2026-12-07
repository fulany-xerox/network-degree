#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SeConnecter.h"
#include "photoviewerdialog.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QApplication>
#include <QDebug>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    tableHachage(nullptr)
{
    ui->setupUi(this);
    NotreConnection();
    initialiserTableHachage();

    // Ajout du widget d'accueil
    homeWidget = new HomeWidget(this);
    setCentralWidget(homeWidget);

    setWindowTitle("GalléTech");
    setWindowIcon(QIcon(":/assets/logo_galletech.svg"));

    // Style global pour menus noirs et texte bleu clair
    qApp->setStyleSheet(R"(
QMenuBar {
    background: #181818;
    color: #42aaff;
    font-size: 15px;
}
QMenuBar::item {
    background: transparent;
    color: #42aaff;
}
QMenuBar::item:selected {
    background: #222;
    color: #42aaff;
}
QMenu {
    background: #181818;
    color: #42aaff;
    border: 1px solid #222;
}
QMenu::item:selected {
    background: #222;
    color: #42aaff;
}
QMenu::separator {
    height: 1px;
    background: #333;
    margin: 4px 0;
}
)");
}

MainWindow::~MainWindow()
{
    if (tableHachage) {
        delete tableHachage;
    }
    delete ui;
}

void MainWindow::initialiserTableHachage()
{
    tableHachage = new table_hachage();
}

void MainWindow::afficherMessage(const QString &titre, const QString &message)
{
    QMessageBox::information(this, titre, message);
}

// Slots pour le menu Base
void MainWindow::on_actionCharger_triggered()
{
    if (tableHachage) {
        tableHachage->charger();
        afficherMessage("Chargement", QString("Données chargées avec succès!\nNombre de maisons: %1")
                       .arg(tableHachage->size()));
    }
}

void MainWindow::on_actionAfficher_triggered()
{
    if (tableHachage && !tableHachage->Est_vide()) {
        tableHachage->affiche();
        afficherMessage("Affichage", "Les données ont été affichées dans la console de débogage.");
    } else {
        afficherMessage("Affichage", "Aucune donnée à afficher. Veuillez d'abord charger des données.");
    }
}

void MainWindow::on_actionTaille_triggered()
{
    if (tableHachage) {
        int taille = tableHachage->size();
        afficherMessage("Taille", QString("Nombre de maisons dans la table: %1").arg(taille));
    }
}

void MainWindow::on_actionSauvegarder_triggered()
{
    if (tableHachage && !tableHachage->Est_vide()) {
        tableHachage->sauvegarder();
    } else {
        afficherMessage("Sauvegarde", "Aucune donnée à sauvegarder.");
    }
}

void MainWindow::on_actionQuitter_triggered()
{
    QApplication::quit();
}

// Slots pour le menu Maison
void MainWindow::on_actionRecherche_triggered()
{
    if (!tableHachage || tableHachage->Est_vide()) {
        afficherMessage("Recherche", "Aucune donnée disponible. Veuillez d'abord charger des données.");
        return;
    }

    bool ok;
    QString cle = QInputDialog::getText(this, "Recherche de maison",
                                       "Entrez l'ID de la maison à rechercher:",
                                       QLineEdit::Normal, "", &ok);

    if (ok && !cle.isEmpty()) {
        if (tableHachage->contient(cle)) {
            VALEUR valeur = tableHachage->get(cle);

            // Créer un message détaillé avec les informations de la maison
            QString info = QString("Maison trouvée:\n\n"
                                 "ID: %1\n"
                                 "Type: %2\n"
                                 "Standing: %3\n"
                                 "Modèle: %4\n"
                                 "Chambres: %5\n"
                                 "Toilettes: %6\n"
                                 "Description: %7\n"
                                 "Nombre de photos: %8\n\n"
                                 "Voulez-vous voir les photos de cette maison ?")
                         .arg(cle)
                         .arg(valeur.type)
                         .arg(valeur.standing)
                         .arg(valeur.modele)
                         .arg(valeur.nombre_de_chambre)
                         .arg(valeur.nombre_de_toilettes)
                         .arg(valeur.description)
                         .arg(valeur.photos.size());

            // Créer une boîte de dialogue personnalisée avec boutons
            QMessageBox msgBox(this);
            msgBox.setWindowTitle("Résultat de recherche");
            msgBox.setText(info);
            msgBox.setIcon(QMessageBox::Information);

            QPushButton* viewPhotosButton = nullptr;
            if (!valeur.photos.isEmpty()) {
                viewPhotosButton = msgBox.addButton("Voir les photos", QMessageBox::ActionRole);
            }
            QPushButton* okButton = msgBox.addButton("OK", QMessageBox::AcceptRole);

            msgBox.exec();

            // Vérifier quel bouton a été cliqué
            if (viewPhotosButton && msgBox.clickedButton() == viewPhotosButton) {
                // Ouvrir le visualiseur de photos
                PhotoViewerDialog* photoDialog = new PhotoViewerDialog(valeur.photos, this);
                photoDialog->exec();
                delete photoDialog;
            }

        } else {
            afficherMessage("Résultat de recherche", "Maison non trouvée.");
        }
    }
}

void MainWindow::on_actionInserer_triggered()
{
    if (!tableHachage) {
        return;
    }

    bool ok;
    QString cle = QInputDialog::getText(this, "Insérer une maison",
                                       "Entrez l'ID de la maison:",
                                       QLineEdit::Normal, "", &ok);

    if (ok && !cle.isEmpty()) {
        if (tableHachage->contient(cle)) {
            afficherMessage("Insertion", "Une maison avec cet ID existe déjà.");
            return;
        }

        QString type = QInputDialog::getText(this, "Type de maison",
                                           "Entrez le type de maison:",
                                           QLineEdit::Normal, "", &ok);
        if (!ok) return;

        QString standing = QInputDialog::getText(this, "Standing",
                                               "Entrez le standing:",
                                               QLineEdit::Normal, "", &ok);
        if (!ok) return;

        QString modele = QInputDialog::getText(this, "Modèle",
                                             "Entrez le modèle:",
                                             QLineEdit::Normal, "", &ok);
        if (!ok) return;

        int chambres = QInputDialog::getInt(this, "Chambres",
                                          "Nombre de chambres:",
                                          1, 1, 20, 1, &ok);
        if (!ok) return;

        int toilettes = QInputDialog::getInt(this, "Toilettes",
                                           "Nombre de toilettes:",
                                           1, 1, 10, 1, &ok);
        if (!ok) return;

        QString description = QInputDialog::getText(this, "Description",
                                                  "Entrez la description:",
                                                  QLineEdit::Normal, "", &ok);
        if (!ok) return;

        QVector<QString> photos; // Vide pour l'instant
        VALEUR valeur = creerVal(type, standing, chambres, toilettes, modele, description, photos);

        tableHachage->inserer(cle, valeur);
        afficherMessage("Insertion", "Maison insérée avec succès!");
    }
}

void MainWindow::on_actionSupprimer_triggered()
{
    if (!tableHachage || tableHachage->Est_vide()) {
        afficherMessage("Suppression", "Aucune donnée disponible.");
        return;
    }

    bool ok;
    QString cle = QInputDialog::getText(this, "Supprimer une maison",
                                       "Entrez l'ID de la maison à supprimer:",
                                       QLineEdit::Normal, "", &ok);

    if (ok && !cle.isEmpty()) {
        if (tableHachage->contient(cle)) {
            tableHachage->supprimer(cle);
            afficherMessage("Suppression", "Maison supprimée avec succès!");
        } else {
            afficherMessage("Suppression", "Maison non trouvée.");
        }
    }
}

// Slots pour le menu FonctionHachage
void MainWindow::on_actionF1_2_triggered()
{
    if (tableHachage) {
        tableHachage->setHachage_actuelle(1);
        afficherMessage("Fonction de hachage", "Fonction de hachage F1 activée.");
    }
}

void MainWindow::on_actionF2_2_triggered()
{
    if (tableHachage) {
        tableHachage->setHachage_actuelle(2);
        afficherMessage("Fonction de hachage", "Fonction de hachage F2 activée.");
    }
}

void MainWindow::on_actionF3_2_triggered()
{
    if (tableHachage) {
        tableHachage->setHachage_actuelle(3);
        afficherMessage("Fonction de hachage", "Fonction de hachage F3 activée.");
    }
}

void MainWindow::on_actionSansHach_triggered()
{
    if (tableHachage) {
        tableHachage->setHachage_actuelle(4);
        afficherMessage("Fonction de hachage", "Mode sans hachage activé (stockage séquentiel).");
    }
}

// Slots pour le menu Courbe
void MainWindow::on_actionHachage_SansHachage_triggered()
{
    // Afficher la fenêtre de comparaison des fonctions de hachage
    HashComparisonDialog* dialog = new HashComparisonDialog(this);
    dialog->exec();
    delete dialog;
}

void MainWindow::on_actionHachage_fi_hachage_fi_triggered()
{
    // Afficher la fenêtre de comparaison des fonctions de hachage
    HashComparisonDialog* dialog = new HashComparisonDialog(this);
    dialog->exec();
    delete dialog;
}

void MainWindow::on_actionAfficherMaisons_triggered()
{
    if (!tableHachage || tableHachage->Est_vide()) {
        afficherMessage("Affichage", "Aucune maison à afficher. Veuillez d'abord charger des données.");
        return;
    }

    DisplayHouseDialog* dialog = new DisplayHouseDialog(tableHachage, this);
    dialog->exec();
}
