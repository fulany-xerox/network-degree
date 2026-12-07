#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "dialogrequisition.h"

#include "ordonnancement.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    DialogRequisition* dRequisition;

    void afficher_processus();


private slots:
    void on_actionG_n_rer_triggered();

    void on_actionQuitter_triggered();

    void on_actionFIFO_triggered();

    void on_actionSJF_triggered();

    void on_actionPriorite_triggered();

    void on_actionAfficher_triggered();

private:
    Ui::MainWindow *ui;

    float afficherTab[3];
    float afficherTab2[3];

    Ordonnancement* monOrdonnancement;

};

#endif // MAINWINDOW_H
