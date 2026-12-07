#ifndef HOMEWIDGET_H
#define HOMEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QVBoxLayout>
#include <QHBoxLayout>

class HomeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HomeWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QLabel *iconLabel;
    QLabel *titleLabel;
    QLabel *welcomeLabel;
    QPropertyAnimation *titleAnim;
    QPropertyAnimation *welcomeAnim;
};

#endif // HOMEWIDGET_H 