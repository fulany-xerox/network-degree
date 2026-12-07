#ifndef DIALOGREQUISITION_H
#define DIALOGREQUISITION_H

#include <QDialog>
#include "dialogarrivee.h"

namespace Ui {
class DialogRequisition;
}

class DialogRequisition : public QDialog
{
    Q_OBJECT

public:
    explicit DialogRequisition(QWidget *parent = nullptr);
    ~DialogRequisition();

    int getReponseRequisition();

    DialogArrivee* dArrivee;


private slots:

    void on_validerRequisition_clicked();


private:
    Ui::DialogRequisition *ui;

private:
    int reponseRequisition;
};

#endif // DIALOGREQUISITION_H
