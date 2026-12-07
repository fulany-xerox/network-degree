#ifndef HASHCOMPARISONWIDGET_H
#define HASHCOMPARISONWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QColor>

class HashComparisonWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HashComparisonWidget(QWidget *parent = nullptr);
    ~HashComparisonWidget();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void updateChart();

private:
    void drawChart(QPainter &painter);
    void drawAxis(QPainter &painter);
    void drawCurves(QPainter &painter);
    void drawLegend(QPainter &painter);
    
    // Fonctions de hachage simulées
    double sansHachage(double n);
    double hachageFi(double n);
    double hachageFj(double n);
    
    QPushButton *updateButton;
    QLabel *titleLabel;
    
    // Paramètres du graphique
    int chartWidth;
    int chartHeight;
    int margin;
    double minX, maxX;
    double minY, maxY;
};

#endif // HASHCOMPARISONWIDGET_H 