#ifndef PROCESSUS_H
#define PROCESSUS_H

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef struct{
    int tempsArrivee;
    int priorite;
    int tempsRestant;
}Proprietes;

class Processus
{
private:
    int idProcessus;
    int tempsExecution;
    Proprietes proprietes;


public:
    //Constructeur et destructeur
    Processus(int);
    ~Processus();

    //Methodes geteurs
    void set_tempsExecution(int);
    void set_tempsArrivee(int);
    void set_priorite(int);
    void set_TempsRestant();

    //Methodes seteurs
    int get_idProcessus();
    int get_tempsExecution();
    int get_tempsArrivee();
    int get_priorite();
    int get_tempsRestant();
};

#endif // PROCESSUS_H
