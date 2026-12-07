#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>

#include <QString>

#include "dialogarrivee.h"
#include "dialogrequisition.h"


#define NBMAX 5


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{

    ui->setupUi(this);

    dRequisition = new DialogRequisition(this);

    dRequisition->show();

    ui->stackedWidget->setVisible(false);

    monOrdonnancement = new Ordonnancement(1, 5, false, false);


    ui->actionFIFO->disconnect();
    ui->actionSJF->disconnect();
    ui->actionPriorite->disconnect();

    connect(ui->actionG_n_rer, SIGNAL(triggered()), this, SLOT(on_actionG_n_rer_triggered()));
    connect(ui->actionFIFO, SIGNAL(triggered()), this, SLOT(on_actionFIFO_triggered));
    connect(ui->actionSJF, SIGNAL(triggered()), this, SLOT(on_actionSJF_triggered));
    connect(ui->actionPriorite, SIGNAL(triggered()), this, SLOT(on_actionPriorite_triggered));
    connect(ui->actionAfficher, SIGNAL(triggered()), this, SLOT(on_actionAfficher_triggered));

}

MainWindow::~MainWindow()
{
    delete ui;

}



void MainWindow::on_actionG_n_rer_triggered()
{

    //monOrdonnancement->effacer_processus();

    ui->stackedWidget->setVisible(true);

    ui->tmsejour->setVisible(false);
    ui->valtmsejour->setVisible(false);

    ui->tmattente->setVisible(false);
    ui->valtmattente->setVisible(false);

    if(this->dRequisition->getReponseRequisition()==1 && this->dRequisition->dArrivee->getReponseArrivee()==1)
    {
        monOrdonnancement->set_requisition(true);
        monOrdonnancement->set_arrivee(true);
        ui->labelRequisition->setText("Avec Requisition");
    }
    else if(this->dRequisition->getReponseRequisition()==1 && this->dRequisition->dArrivee->getReponseArrivee()==0)
    {
        monOrdonnancement->set_requisition(true);
        monOrdonnancement->set_arrivee(false);
        ui->labelRequisition->setText("Avec Requisition");
    }
    else if(this->dRequisition->getReponseRequisition()==0 && this->dRequisition->dArrivee->getReponseArrivee()==1)
    {
        monOrdonnancement->set_requisition(false);
        monOrdonnancement->set_arrivee(true);
        ui->labelRequisition->setText("Sans Requisition");
    }
    else
    {
        monOrdonnancement->set_requisition(false);
        monOrdonnancement->set_arrivee(false);
        ui->labelRequisition->setText("Sans Requisition");
    }

    Processus **p = new Processus* [5];



    for(int i = 0; i < NBMAX; i++)
    {
        p[i] = new Processus(i+1);
        p[i]->set_tempsExecution((rand() % 9) + 1);

        if(this->dRequisition->dArrivee->getReponseArrivee() == 0)
            p[i]->set_tempsArrivee(rand() % 3);
        else
            p[i]->set_tempsArrivee(0);

        p[i]->set_priorite((rand() % 2) + 1);

        monOrdonnancement->ajouterProcessus(p[i]);

        ui->stackedWidget->setCurrentIndex(0);

        ui->tableProcessus->setItem(i, 0, new QTableWidgetItem(QString::number(p[i]->get_idProcessus())));
        ui->tableProcessus->setItem(i, 1, new QTableWidgetItem(QString::number(p[i]->get_tempsExecution())));
        ui->tableProcessus->setItem(i, 2, new QTableWidgetItem(QString::number(p[i]->get_tempsArrivee())));
        ui->tableProcessus->setItem(i, 3, new QTableWidgetItem(QString::number(p[i]->get_priorite())));
    }






    ui->actionG_n_rer->disconnect();

    connect(ui->actionFIFO, SIGNAL(triggered()),this, SLOT(on_actionFIFO_triggered()));
    connect(ui->actionSJF, SIGNAL(triggered()),this, SLOT(on_actionSJF_triggered()));
    connect(ui->actionPriorite, SIGNAL(triggered()),this, SLOT(on_actionPriorite_triggered()));
}


void MainWindow::on_actionQuitter_triggered()
{
    this->close();
}


void MainWindow::on_actionFIFO_triggered()
{
    ui->tmsejour->setVisible(true);
    ui->valtmsejour->setVisible(true);

    ui->tmattente->setVisible(true);
    ui->valtmattente->setVisible(true);

    ui->stackedWidget->setCurrentIndex(0);

    if(this->dRequisition->getReponseRequisition() == 0)
    {
        monOrdonnancement->set_FIFO_sans_tempsMoyenSejour();
        ui->tmsejour->setText("Temps Moyen de Sejour : FIFO ");
        ui->tmattente->setText("Temps Moyen d'Attente : FIFO");
    }
    else
    {
        monOrdonnancement->set_FIFO_avec_tempsMoyenSejour();
        ui->tmsejour->setText("Temps Moyen de Sejour : TOURNIQUET ");
        ui->tmattente->setText("Temps Moyen d'Attente : TOURNIQUET");
    }
    vector<Recapitulatif> tabRec = monOrdonnancement->get_tableau();

    for(int i = 0; i < NBMAX; i++)
    {
        ui->tableProcessus->setItem(i, 0, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_idProcessus())));
        ui->tableProcessus->setItem(i, 1, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsExecution())));
        ui->tableProcessus->setItem(i, 2, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsArrivee())));
        ui->tableProcessus->setItem(i, 3, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_priorite())));

        ui->tableProcessus->setItem(i, 4, new QTableWidgetItem(QString::number(tabRec[i].tempsSejour)));
        ui->tableProcessus->setItem(i, 5, new QTableWidgetItem(QString::number(tabRec[i].tempsArret)));
    }

    ui->valtmsejour->setText(QString::number(monOrdonnancement->get_tempsMoyenSejour()));
    ui->valtmattente->setText(QString::number(monOrdonnancement->get_tempsMoyenAttente()));


}


void MainWindow::on_actionSJF_triggered()
{

    ui->stackedWidget->setCurrentIndex(0);

    if(this->dRequisition->getReponseRequisition() == 0)
        monOrdonnancement->set_SJF_sans_tempsMoyenSejour();


    vector<Recapitulatif> tabRec = monOrdonnancement->get_tableau();

    for(int i = 0; i < NBMAX; i++)
    {
        ui->tableProcessus->setItem(i, 0, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_idProcessus())));
        ui->tableProcessus->setItem(i, 1, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsExecution())));
        ui->tableProcessus->setItem(i, 2, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsArrivee())));
        ui->tableProcessus->setItem(i, 3, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_priorite())));

        ui->tableProcessus->setItem(i, 4, new QTableWidgetItem(QString::number(tabRec[i].tempsSejour)));
        ui->tableProcessus->setItem(i, 5, new QTableWidgetItem(QString::number(tabRec[i].tempsArret)));
    }

    ui->tmsejour->setText("Temps Moyen de Sejour : SJF ");
    ui->valtmsejour->setText(QString::number(monOrdonnancement->get_tempsMoyenSejour()));

    ui->tmattente->setText("Temps Moyen d'Attente : SJF ");
    ui->valtmattente->setText(QString::number(monOrdonnancement->get_tempsMoyenAttente()));

    ui->tmsejour->setVisible(true);
    ui->valtmsejour->setVisible(true);

    ui->tmattente->setVisible(true);
    ui->valtmattente->setVisible(true);
}


void MainWindow::on_actionPriorite_triggered()
{
    ui->stackedWidget->setCurrentIndex(0);

    if(this->dRequisition->getReponseRequisition() == 0)
        monOrdonnancement->set_priorite_sans_tempsMoyenSejour();
    vector<Recapitulatif> tabRec = monOrdonnancement->get_tableau();

    for(int i = 0; i < NBMAX; i++)
    {
        ui->tableProcessus->setItem(i, 0, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_idProcessus())));
        ui->tableProcessus->setItem(i, 1, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsExecution())));
        ui->tableProcessus->setItem(i, 2, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_tempsArrivee())));
        ui->tableProcessus->setItem(i, 3, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(monOrdonnancement->recherche_processus(tabRec[i].id)).get_priorite())));

        ui->tableProcessus->setItem(i, 4, new QTableWidgetItem(QString::number(tabRec[i].tempsSejour)));
        ui->tableProcessus->setItem(i, 5, new QTableWidgetItem(QString::number(tabRec[i].tempsArret)));
    }

    ui->tmsejour->setText("Temps Moyen de Sejour : PRIORITE ");
    ui->valtmsejour->setText(QString::number(monOrdonnancement->get_tempsMoyenSejour()));

    ui->tmsejour->setText("Temps Moyen d'Attente: PRIORITE ");
    ui->valtmattente->setText(QString::number(monOrdonnancement->get_tempsMoyenAttente()));

    ui->tmsejour->setVisible(true);
    ui->valtmsejour->setVisible(true);

    ui->tmattente->setVisible(true);
    ui->valtmattente->setVisible(true);
}


void MainWindow::on_actionAfficher_triggered()
{
    ui->stackedWidget->setCurrentIndex(1);

    vector <Recapitulatif> tabRec (5);



    for(int i = 0; i < NBMAX; i++)
    {
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(monOrdonnancement->get_processus(i).get_idProcessus())));

        if(dRequisition->getReponseRequisition()== 0)
            monOrdonnancement->set_FIFO_sans_tempsMoyenSejour();
        else
            monOrdonnancement->set_FIFO_avec_tempsMoyenSejour();

        tabRec = monOrdonnancement->get_tableau();

        for (int j = 0; j < NBMAX; j++)
        {
            if(monOrdonnancement->get_processus(i).get_idProcessus() == tabRec[j].id)
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QString::number(tabRec[j].tempsSejour)));
        }

        monOrdonnancement->set_SJF_sans_tempsMoyenSejour();
        tabRec = monOrdonnancement->get_tableau();

        for (int j = 0; j < NBMAX; j++)
        {

            if(monOrdonnancement->get_processus(i).get_idProcessus() == tabRec[j].id)
                ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(tabRec[j].tempsSejour)));
        }

        monOrdonnancement->set_priorite_sans_tempsMoyenSejour();
        tabRec = monOrdonnancement->get_tableau();

        for (int j = 0; j < NBMAX; j++)
        {

            if(monOrdonnancement->get_processus(i).get_idProcessus() == tabRec[j].id)
                ui->tableWidget->setItem(i, 3, new QTableWidgetItem(QString::number(tabRec[j].tempsSejour)));
        }

    }

    if(dRequisition->getReponseRequisition() == 0)
    {
        monOrdonnancement->set_FIFO_sans_tempsMoyenSejour();
    }
    else
    {
        monOrdonnancement->set_FIFO_avec_tempsMoyenSejour();
    }
    afficherTab[0] = monOrdonnancement->get_tempsMoyenSejour();
    afficherTab2[0] = monOrdonnancement->get_tempsMoyenAttente();

    monOrdonnancement->set_SJF_sans_tempsMoyenSejour();
    afficherTab[1] = monOrdonnancement->get_tempsMoyenSejour();
    afficherTab2[1] = monOrdonnancement->get_tempsMoyenAttente();

    monOrdonnancement->set_priorite_sans_tempsMoyenSejour();
    afficherTab[2] = monOrdonnancement->get_tempsMoyenSejour();
    afficherTab2[2] = monOrdonnancement->get_tempsMoyenAttente();

    ui->tableWidget->setItem(5, 0, new QTableWidgetItem("Temps moyen de Sejour"));
    ui->tableWidget->setItem(5, 1, new QTableWidgetItem(QString::number(afficherTab[0])));
    ui->tableWidget->setItem(5, 2, new QTableWidgetItem(QString::number(afficherTab[1])));
    ui->tableWidget->setItem(5, 3, new QTableWidgetItem(QString::number(afficherTab[2])));

    ui->tableWidget->setItem(6, 0, new QTableWidgetItem("Temps moyen d'Attente"));
    ui->tableWidget->setItem(6, 1, new QTableWidgetItem(QString::number(afficherTab2[0])));
    ui->tableWidget->setItem(6, 2, new QTableWidgetItem(QString::number(afficherTab2[1])));
    ui->tableWidget->setItem(6, 3, new QTableWidgetItem(QString::number(afficherTab2[2])));

}




