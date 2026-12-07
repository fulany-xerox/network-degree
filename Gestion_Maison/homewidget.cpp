#include "homewidget.h"
#include <QPixmap>
#include <QFont>
#include <QPalette>
#include <QPainter>
#include <QGraphicsOpacityEffect>

HomeWidget::HomeWidget(QWidget *parent)
    : QWidget(parent)
{
    // Fond sombre
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(20, 20, 20));
    setAutoFillBackground(true);
    setPalette(pal);

    // Layout principal centré
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(30);

    // Logo maison stylisé
    iconLabel = new QLabel(this);
    QPixmap pix(96, 96);
    pix.fill(Qt::transparent);
    QPainter painter(&pix);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QColor(255, 215, 0)); // Jaune or
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(24, 48, 48, 36, 8, 8); // base maison
    QPoint points[3] = { QPoint(24, 48), QPoint(72, 48), QPoint(48, 24) };
    painter.setBrush(QColor(255, 235, 59)); // Jaune clair
    painter.drawPolygon(points, 3); // toit
    painter.setBrush(QColor(255,255,255));
    painter.drawRect(44, 66, 8, 18); // porte
    painter.end();
    iconLabel->setPixmap(pix);
    iconLabel->setAlignment(Qt::AlignCenter);

    // Titre GalléTech
    titleLabel = new QLabel("GalléTech", this);
    QFont titleFont("Montserrat", 38, QFont::Bold);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #fff; letter-spacing: 2px; text-shadow: 0 4px 16px #FFD70080;");
    // Opacité pour animation
    QGraphicsOpacityEffect *titleEffect = new QGraphicsOpacityEffect(titleLabel);
    titleLabel->setGraphicsEffect(titleEffect);
    titleEffect->setOpacity(0.0);

    // Message de bienvenue animé
    welcomeLabel = new QLabel("Bienvenue dans GalléTech", this);
    QFont f("Montserrat", 24, QFont::Bold);
    welcomeLabel->setFont(f);
    welcomeLabel->setStyleSheet("color: #42aaff;");
    welcomeLabel->setAlignment(Qt::AlignCenter);
    QGraphicsOpacityEffect *welcomeEffect = new QGraphicsOpacityEffect(welcomeLabel);
    welcomeLabel->setGraphicsEffect(welcomeEffect);
    welcomeEffect->setOpacity(0.0);

    mainLayout->addStretch();
    mainLayout->addWidget(iconLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(welcomeLabel);
    mainLayout->addStretch();
    setLayout(mainLayout);

    // Animation du titre (fade-in)
    titleAnim = new QPropertyAnimation(titleEffect, "opacity", this);
    titleAnim->setDuration(1200);
    titleAnim->setStartValue(0.0);
    titleAnim->setEndValue(1.0);
    titleAnim->setEasingCurve(QEasingCurve::OutCubic);
    titleAnim->start();

    // Animation du message de bienvenue (fade-in après le titre)
    welcomeAnim = new QPropertyAnimation(welcomeEffect, "opacity", this);
    welcomeAnim->setDuration(1200);
    welcomeAnim->setStartValue(0.0);
    welcomeAnim->setEndValue(1.0);
    welcomeAnim->setEasingCurve(QEasingCurve::OutCubic);
    connect(titleAnim, &QPropertyAnimation::finished, this, [this]() {
        this->welcomeAnim->start();
    });
}

void HomeWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    QLinearGradient grad(rect().topLeft(), rect().bottomRight());
    grad.setColorAt(0, QColor(30, 30, 30));
    grad.setColorAt(1, QColor(20, 20, 20));
    painter.fillRect(rect(), grad);
} 