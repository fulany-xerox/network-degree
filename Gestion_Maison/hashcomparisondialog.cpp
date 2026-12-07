#include "hashcomparisondialog.h"
#include <QApplication>

HashComparisonDialog::HashComparisonDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Comparaison des Fonctions de Hachage");
    setModal(true);
    setMinimumSize(800, 600);
    
    // Création de l'interface
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Description
    descriptionLabel = new QLabel(
        "Ce graphique compare les performances de trois approches :\n"
        "• Sans hachage : Recherche linéaire O(n)\n"
        "• Hachage (fi) : Fonction de hachage optimisée\n"
        "• Hachage (fj) : Fonction de hachage alternative"
    );
    descriptionLabel->setAlignment(Qt::AlignCenter);
    descriptionLabel->setWordWrap(true);
    QFont descFont = descriptionLabel->font();
    descFont.setPointSize(10);
    descriptionLabel->setFont(descFont);
    
    // Widget de comparaison
    hashWidget = new HashComparisonWidget(this);
    
    // Bouton de fermeture
    closeButton = new QPushButton("Fermer");
    closeButton->setFixedSize(100, 30);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addWidget(hashWidget);
    mainLayout->addLayout(buttonLayout);
    
    connect(closeButton, &QPushButton::clicked, this, &HashComparisonDialog::closeDialog);
    
    setLayout(mainLayout);
}

HashComparisonDialog::~HashComparisonDialog()
{
}

void HashComparisonDialog::closeDialog()
{
    accept();
} 