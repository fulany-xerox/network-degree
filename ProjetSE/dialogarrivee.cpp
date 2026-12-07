#include "dialogarrivee.h"
#include "ui_dialogarrivee.h"


DialogArrivee::DialogArrivee(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogArrivee)
{
    ui->setupUi(this);

    connect(ui->validerArrivee, SIGNAL(clicked()), this, SLOT(on_valider_arrivee_clicked()));
}

DialogArrivee::~DialogArrivee()
{
    delete ui;
}



int DialogArrivee::getReponseArrivee()
{
    return reponseArrivee;
}


void DialogArrivee::on_validerArrivee_clicked()
{
    if(ui->memeTemps->isChecked())
    {
        reponseArrivee = 1;

    }
    else if(ui->diffTemps->isChecked())
    {
        reponseArrivee = 0;

    }
    else
    {
        return;
    }

    this->close();
}

