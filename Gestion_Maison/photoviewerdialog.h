#ifndef PHOTOVIEWERDIALOG_H
#define PHOTOVIEWERDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVector>
#include <QString>
#include <QPixmap>
#include <QKeyEvent>

class PhotoViewerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PhotoViewerDialog(const QVector<QString>& photos, QWidget *parent = nullptr);

private slots:
    void showPreviousPhoto();
    void showNextPhoto();

private:
    void setupUI();
    void updatePhoto();
    void updateButtons();

    QVector<QString> photoList;
    int currentIndex;

    QLabel* photoLabel;
    QLabel* counterLabel;
    QPushButton* previousButton;
    QPushButton* nextButton;
    QPushButton* closeButton;

    QVBoxLayout* mainLayout;
    QHBoxLayout* buttonLayout;
};

#endif // PHOTOVIEWERDIALOG_H
