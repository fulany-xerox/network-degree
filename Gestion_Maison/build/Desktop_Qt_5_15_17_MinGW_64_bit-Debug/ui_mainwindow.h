/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.17
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionCharger;
    QAction *actionAfficher;
    QAction *actionTaille;
    QAction *actionSauvegarder;
    QAction *actionQuitter;
    QAction *actionRecherche;
    QAction *actionInserer;
    QAction *actionSupprimer;
    QAction *actionF1_2;
    QAction *actionF2_2;
    QAction *actionF3_2;
    QAction *actionSansHach;
    QAction *actionHachage_SansHachage;
    QAction *actionHachage_fi_hachage_fi;
    QAction *actionAfficherMaisons;
    QMenuBar *menuBar;
    QMenu *menuBase;
    QMenu *menuMaison;
    QMenu *menuFonctionHachage;
    QMenu *menuCourbe;
    QMenu *menuAide;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(663, 310);
        actionCharger = new QAction(MainWindow);
        actionCharger->setObjectName(QString::fromUtf8("actionCharger"));
        actionAfficher = new QAction(MainWindow);
        actionAfficher->setObjectName(QString::fromUtf8("actionAfficher"));
        actionTaille = new QAction(MainWindow);
        actionTaille->setObjectName(QString::fromUtf8("actionTaille"));
        actionSauvegarder = new QAction(MainWindow);
        actionSauvegarder->setObjectName(QString::fromUtf8("actionSauvegarder"));
        actionQuitter = new QAction(MainWindow);
        actionQuitter->setObjectName(QString::fromUtf8("actionQuitter"));
        actionRecherche = new QAction(MainWindow);
        actionRecherche->setObjectName(QString::fromUtf8("actionRecherche"));
        actionInserer = new QAction(MainWindow);
        actionInserer->setObjectName(QString::fromUtf8("actionInserer"));
        actionSupprimer = new QAction(MainWindow);
        actionSupprimer->setObjectName(QString::fromUtf8("actionSupprimer"));
        actionF1_2 = new QAction(MainWindow);
        actionF1_2->setObjectName(QString::fromUtf8("actionF1_2"));
        actionF2_2 = new QAction(MainWindow);
        actionF2_2->setObjectName(QString::fromUtf8("actionF2_2"));
        actionF3_2 = new QAction(MainWindow);
        actionF3_2->setObjectName(QString::fromUtf8("actionF3_2"));
        actionSansHach = new QAction(MainWindow);
        actionSansHach->setObjectName(QString::fromUtf8("actionSansHach"));
        actionHachage_SansHachage = new QAction(MainWindow);
        actionHachage_SansHachage->setObjectName(QString::fromUtf8("actionHachage_SansHachage"));
        actionHachage_fi_hachage_fi = new QAction(MainWindow);
        actionHachage_fi_hachage_fi->setObjectName(QString::fromUtf8("actionHachage_fi_hachage_fi"));
        actionAfficherMaisons = new QAction(MainWindow);
        actionAfficherMaisons->setObjectName(QString::fromUtf8("actionAfficherMaisons"));
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 663, 17));
        menuBase = new QMenu(menuBar);
        menuBase->setObjectName(QString::fromUtf8("menuBase"));
        menuMaison = new QMenu(menuBar);
        menuMaison->setObjectName(QString::fromUtf8("menuMaison"));
        menuFonctionHachage = new QMenu(menuBar);
        menuFonctionHachage->setObjectName(QString::fromUtf8("menuFonctionHachage"));
        menuCourbe = new QMenu(menuBar);
        menuCourbe->setObjectName(QString::fromUtf8("menuCourbe"));
        menuAide = new QMenu(menuBar);
        menuAide->setObjectName(QString::fromUtf8("menuAide"));
        MainWindow->setMenuBar(menuBar);

        menuBar->addAction(menuBase->menuAction());
        menuBar->addAction(menuMaison->menuAction());
        menuBar->addAction(menuFonctionHachage->menuAction());
        menuBar->addAction(menuCourbe->menuAction());
        menuBar->addAction(menuAide->menuAction());
        menuBase->addAction(actionCharger);
        menuBase->addAction(actionAfficher);
        menuBase->addAction(actionTaille);
        menuBase->addAction(actionSauvegarder);
        menuBase->addAction(actionQuitter);
        menuMaison->addAction(actionRecherche);
        menuMaison->addAction(actionInserer);
        menuMaison->addAction(actionSupprimer);
        menuMaison->addAction(actionAfficherMaisons);
        menuFonctionHachage->addAction(actionF1_2);
        menuFonctionHachage->addAction(actionF2_2);
        menuFonctionHachage->addAction(actionF3_2);
        menuFonctionHachage->addAction(actionSansHach);
        menuCourbe->addAction(actionHachage_SansHachage);
        menuCourbe->addAction(actionHachage_fi_hachage_fi);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionCharger->setText(QCoreApplication::translate("MainWindow", "Charger", nullptr));
        actionAfficher->setText(QCoreApplication::translate("MainWindow", "Afficher", nullptr));
        actionTaille->setText(QCoreApplication::translate("MainWindow", "Taille", nullptr));
        actionSauvegarder->setText(QCoreApplication::translate("MainWindow", "Sauvegarder", nullptr));
        actionQuitter->setText(QCoreApplication::translate("MainWindow", "Quitter", nullptr));
        actionRecherche->setText(QCoreApplication::translate("MainWindow", "Recherche", nullptr));
        actionInserer->setText(QCoreApplication::translate("MainWindow", "Inserer", nullptr));
        actionSupprimer->setText(QCoreApplication::translate("MainWindow", "Supprimer", nullptr));
        actionF1_2->setText(QCoreApplication::translate("MainWindow", "f1", nullptr));
        actionF2_2->setText(QCoreApplication::translate("MainWindow", "f2", nullptr));
        actionF3_2->setText(QCoreApplication::translate("MainWindow", "f3", nullptr));
        actionSansHach->setText(QCoreApplication::translate("MainWindow", "SansHach", nullptr));
        actionHachage_SansHachage->setText(QCoreApplication::translate("MainWindow", "Hachage/SansHachage", nullptr));
        actionHachage_fi_hachage_fi->setText(QCoreApplication::translate("MainWindow", "Hachage(fi)/hachage(fi)", nullptr));
        actionAfficherMaisons->setText(QCoreApplication::translate("MainWindow", "Afficher Maisons", nullptr));
        menuBase->setTitle(QCoreApplication::translate("MainWindow", "Base", nullptr));
        menuMaison->setTitle(QCoreApplication::translate("MainWindow", "Maison", nullptr));
        menuFonctionHachage->setTitle(QCoreApplication::translate("MainWindow", "FonctionHachage", nullptr));
        menuCourbe->setTitle(QCoreApplication::translate("MainWindow", "Courbe", nullptr));
        menuAide->setTitle(QCoreApplication::translate("MainWindow", "aide", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
