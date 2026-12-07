#include "hashcomparisonwidget.h"
#include <QApplication>
#include <QPainterPath>
#include <QFontMetrics>
#include <cmath>

HashComparisonWidget::HashComparisonWidget(QWidget *parent)
    : QWidget(parent)
    , chartWidth(600)
    , chartHeight(400)
    , margin(50)
    , minX(0)
    , maxX(1000)
    , minY(0)
    , maxY(1000)
{
    setMinimumSize(chartWidth + 2 * margin, chartHeight + 2 * margin + 100);
    
    // Création de l'interface
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    titleLabel = new QLabel("Comparaison des Fonctions de Hachage");
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    
    updateButton = new QPushButton("Actualiser le Graphique");
    
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(updateButton);
    
    connect(updateButton, &QPushButton::clicked, this, &HashComparisonWidget::updateChart);
    
    setLayout(mainLayout);
}

HashComparisonWidget::~HashComparisonWidget()
{
}

void HashComparisonWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Dessiner le graphique
    drawChart(painter);
}

void HashComparisonWidget::drawChart(QPainter &painter)
{
    // Dessiner les axes
    drawAxis(painter);
    
    // Dessiner les courbes
    drawCurves(painter);
    
    // Dessiner la légende
    drawLegend(painter);
}

void HashComparisonWidget::drawAxis(QPainter &painter)
{
    QPen axisPen(Qt::black, 2);
    painter.setPen(axisPen);
    
    // Axe X
    painter.drawLine(margin, height() - margin - 50, 
                    width() - margin, height() - margin - 50);
    
    // Axe Y
    painter.drawLine(margin, margin + 50, 
                    margin, height() - margin - 50);
    
    // Graduations axe X
    painter.setFont(QFont("Arial", 8));
    for (int i = 0; i <= 10; ++i) {
        int x = margin + (i * (width() - 2 * margin)) / 10;
        double value = minX + (maxX - minX) * i / 10.0;
        painter.drawLine(x, height() - margin - 55, x, height() - margin - 45);
        painter.drawText(x - 20, height() - margin - 35, 
                        QString::number(value, 'f', 0));
    }
    
    // Graduations axe Y
    for (int i = 0; i <= 10; ++i) {
        int y = height() - margin - 50 - (i * (height() - 2 * margin - 100)) / 10;
        double value = minY + (maxY - minY) * i / 10.0;
        painter.drawLine(margin - 5, y, margin + 5, y);
        painter.drawText(10, y + 5, QString::number(value, 'f', 0));
    }
    
    // Labels des axes
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(width() / 2 - 50, height() - 10, "Taille des données (n)");
    
    painter.save();
    painter.translate(20, height() / 2);
    painter.rotate(-90);
    painter.drawText(-50, 0, "Temps de recherche");
    painter.restore();
}

void HashComparisonWidget::drawCurves(QPainter &painter)
{
    int numPoints = 200;
    QPainterPath pathSansHachage, pathHachageFi, pathHachageFj;
    
    bool firstPoint = true;
    
    for (int i = 0; i < numPoints; ++i) {
        double x = minX + (maxX - minX) * i / (numPoints - 1.0);
        double y1 = sansHachage(x);
        double y2 = hachageFi(x);
        double y3 = hachageFj(x);
        
        // Convertir les coordonnées
        int pixelX = margin + (x - minX) * (width() - 2 * margin) / (maxX - minX);
        int pixelY1 = height() - margin - 50 - (y1 - minY) * (height() - 2 * margin - 100) / (maxY - minY);
        int pixelY2 = height() - margin - 50 - (y2 - minY) * (height() - 2 * margin - 100) / (maxY - minY);
        int pixelY3 = height() - margin - 50 - (y3 - minY) * (height() - 2 * margin - 100) / (maxY - minY);
        
        if (firstPoint) {
            pathSansHachage.moveTo(pixelX, pixelY1);
            pathHachageFi.moveTo(pixelX, pixelY2);
            pathHachageFj.moveTo(pixelX, pixelY3);
            firstPoint = false;
        } else {
            pathSansHachage.lineTo(pixelX, pixelY1);
            pathHachageFi.lineTo(pixelX, pixelY2);
            pathHachageFj.lineTo(pixelX, pixelY3);
        }
    }
    
    // Dessiner les courbes
    QPen penSansHachage(Qt::red, 2);
    QPen penHachageFi(Qt::blue, 2);
    QPen penHachageFj(Qt::green, 2);
    
    painter.setPen(penSansHachage);
    painter.drawPath(pathSansHachage);
    
    painter.setPen(penHachageFi);
    painter.drawPath(pathHachageFi);
    
    painter.setPen(penHachageFj);
    painter.drawPath(pathHachageFj);
}

void HashComparisonWidget::drawLegend(QPainter &painter)
{
    int legendX = width() - margin - 150;
    int legendY = margin + 60;
    int lineHeight = 20;
    
    painter.setFont(QFont("Arial", 9));
    
    // Sans hachage
    painter.setPen(QPen(Qt::red, 2));
    painter.drawLine(legendX, legendY, legendX + 30, legendY);
    painter.setPen(Qt::black);
    painter.drawText(legendX + 35, legendY + 5, "Sans hachage");
    
    // Hachage fi
    painter.setPen(QPen(Qt::blue, 2));
    painter.drawLine(legendX, legendY + lineHeight, legendX + 30, legendY + lineHeight);
    painter.setPen(Qt::black);
    painter.drawText(legendX + 35, legendY + lineHeight + 5, "Hachage (fi)");
    
    // Hachage fj
    painter.setPen(QPen(Qt::green, 2));
    painter.drawLine(legendX, legendY + 2 * lineHeight, legendX + 30, legendY + 2 * lineHeight);
    painter.setPen(Qt::black);
    painter.drawText(legendX + 35, legendY + 2 * lineHeight + 5, "Hachage (fj)");
}

void HashComparisonWidget::updateChart()
{
    update(); // Redessiner le widget
}

double HashComparisonWidget::sansHachage(double n)
{
    // Simulation d'une recherche sans hachage (recherche linéaire)
    return n; // Complexité O(n)
}

double HashComparisonWidget::hachageFi(double n)
{
    // Simulation d'une recherche avec hachage (fonction fi)
    return std::log(n + 1) * 50; // Complexité moyenne O(log n)
}

double HashComparisonWidget::hachageFj(double n)
{
    // Simulation d'une recherche avec hachage (fonction fj)
    return std::log(n + 1) * 60; // Légèrement plus lent que fi
} 