#include "PhotoViewerDialog.h"
#include <QPixmap>
#include <QApplication>
#include <QScreen>

PhotoViewerDialog::PhotoViewerDialog(const QVector<QString>& photos, QWidget *parent)
    : QDialog(parent), photoList(photos), currentIndex(0)
{
    setWindowTitle("Visualiseur de Photos");
    setModal(true);

    // Taille de la fenêtre basée sur la taille de l'écran
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
//    int width = qMin(800, screenGeometry.width() * 0.8);
//    int height = qMin(600, screenGeometry.height() * 0.8);
    int maxWidth = static_cast<int>(screenGeometry.width() * 0.8);
    int maxHeight = static_cast<int>(screenGeometry.height() * 0.8);
    int width = qMin(800, maxWidth);
    int height = qMin(600, maxHeight);
    resize(width, height);

    setupUI();

    if (!photoList.isEmpty()) {
        updatePhoto();
        updateButtons();
    }
}

void PhotoViewerDialog::setupUI()
{
    mainLayout = new QVBoxLayout(this);

    // Label pour afficher la photo
    photoLabel = new QLabel();
    photoLabel->setAlignment(Qt::AlignCenter);
    photoLabel->setMinimumSize(400, 300);
    photoLabel->setStyleSheet("border: 2px solid #ccc; background-color: #f9f9f9;");
    photoLabel->setScaledContents(false);
    mainLayout->addWidget(photoLabel);

    // Label pour le compteur
    counterLabel = new QLabel();
    counterLabel->setAlignment(Qt::AlignCenter);
    counterLabel->setStyleSheet("font-weight: bold; margin: 10px;");
    mainLayout->addWidget(counterLabel);

    // Layout pour les boutons
    buttonLayout = new QHBoxLayout();

    previousButton = new QPushButton("← Précédent");
    previousButton->setStyleSheet("QPushButton { padding: 10px 20px; font-size: 14px; }");
    connect(previousButton, &QPushButton::clicked, this, &PhotoViewerDialog::showPreviousPhoto);

    nextButton = new QPushButton("Suivant →");
    nextButton->setStyleSheet("QPushButton { padding: 10px 20px; font-size: 14px; }");
    connect(nextButton, &QPushButton::clicked, this, &PhotoViewerDialog::showNextPhoto);

    closeButton = new QPushButton("Fermer");
    closeButton->setStyleSheet("QPushButton { padding: 10px 20px; font-size: 14px; background-color: #e74c3c; color: white; }");
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    buttonLayout->addWidget(previousButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(nextButton);

    mainLayout->addLayout(buttonLayout);

    // Si aucune photo, afficher un message
    if (photoList.isEmpty()) {
        photoLabel->setText("Aucune photo disponible");
        previousButton->setEnabled(false);
        nextButton->setEnabled(false);
    }
}

void PhotoViewerDialog::updatePhoto()
{
    if (photoList.isEmpty() || currentIndex < 0 || currentIndex >= photoList.size()) {
        photoLabel->setText("Aucune photo disponible");
        return;
    }

    QString photoPath = photoList[currentIndex];
    QPixmap pixmap(photoPath);

    if (!pixmap.isNull()) {
        // Redimensionner l'image pour qu'elle s'adapte au label tout en gardant les proportions
        QSize labelSize = photoLabel->size();
        QPixmap scaledPixmap = pixmap.scaled(labelSize * 0.9, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        photoLabel->setPixmap(scaledPixmap);
    } else {
        photoLabel->setText(QString("Image non trouvée:\n%1").arg(photoPath));
        photoLabel->setStyleSheet("border: 2px solid #e74c3c; background-color: #f9f9f9; color: #e74c3c;");
    }

    // Mettre à jour le compteur
    counterLabel->setText(QString("Photo %1 sur %2").arg(currentIndex + 1).arg(photoList.size()));
}

void PhotoViewerDialog::updateButtons()
{
    if (photoList.isEmpty()) {
        previousButton->setEnabled(false);
        nextButton->setEnabled(false);
        return;
    }

    previousButton->setEnabled(currentIndex > 0);
    nextButton->setEnabled(currentIndex < photoList.size() - 1);
}

void PhotoViewerDialog::showPreviousPhoto()
{
    if (currentIndex > 0) {
        currentIndex--;
        updatePhoto();
        updateButtons();
    }
}

void PhotoViewerDialog::showNextPhoto()
{
    if (currentIndex < photoList.size() - 1) {
        currentIndex++;
        updatePhoto();
        updateButtons();
    }
}
