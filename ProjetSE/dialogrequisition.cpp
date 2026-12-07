#include "dialogrequisition.h"
#include "ui_dialogrequisition.h"

#include "dialogarrivee.h"
#include "mainwindow.h"


DialogRequisition::DialogRequisition(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogRequisition)
{
    ui->setupUi(this);

    dArrivee = new DialogArrivee(this);

    connect(ui->validerRequisition, SIGNAL(clicked()), this, SLOT(on_validerRequisition_clicked));
}

DialogRequisition::~DialogRequisition()
{
    delete ui;
}



int DialogRequisition::getReponseRequisition()
{
    return reponseRequisition;
}


void DialogRequisition::on_validerRequisition_clicked()
{
    if(ui->avecRequisition->isChecked())
    {
        reponseRequisition = 1;

    }
    else if(ui->sansRequisition->isChecked())
    {
        reponseRequisition = 0;

    }
    else
    {
        return;
    }

    this->close();

    dArrivee->show();

}

