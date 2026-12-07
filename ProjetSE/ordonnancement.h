#ifndef ORDONNANCEMENT_H
#define ORDONNANCEMENT_H

#include "processus.h"

typedef struct{
    bool requisition;
    bool arrivee;
    int quantum;
} Criteres;

typedef struct {
    int id;
    int tempsArret;
    int tempsSejour;
}Recapitulatif;

typedef struct{
    int id;
    int tempsExecution;
}historiqueExecution;



class Ordonnancement
{
private:
    int idOrdonnancement;
    Criteres criteres;
    float tempsMoyenSejour;
    float tempMoyenAttente;

    vector<Recapitulatif> tabRecap;
    vector<historiqueExecution> tabHistorique;

    int nombreProcessus;
    int nombreMax;
    Processus** tableauProcessus;

public:
    //Constructur et destructeur
    Ordonnancement(int, int, bool, bool);
    ~Ordonnancement();

    //ajouter un processus dans le tableau
    void ajouterProcessus(Processus*);

    //seteurs tempsMoyenSejour algorithmes d'ordonnancement sans requisition
    void set_FIFO_sans_tempsMoyenSejour();
    void set_SJF_sans_tempsMoyenSejour();
    void set_priorite_sans_tempsMoyenSejour();

    //seteurs tempsMoyenSejour algorithmes d'ordonnancement avec requisition
    void set_FIFO_avec_tempsMoyenSejour();
    void set_SJF_avec_tempsMoyenSejour();
    void set_priorite_avec_tempsMoyenSejour();

    //seteurs
    void set_quantum(int);
    void set_requisition(bool);
    void set_arrivee(bool);

    //getteurs
    float get_tempsMoyenSejour();
    float get_tempsMoyenAttente();
    int get_quantum();
    vector<Recapitulatif> get_tableau();

    Processus get_processus(int);

    int recherche_processus(int);

    void effacer_processus();

    void afficher();



};

#endif // ORDONNANCEMENT_H
