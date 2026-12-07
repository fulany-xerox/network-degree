#include "processus.h"

Processus::Processus(int valeur)
{
    idProcessus = valeur;
    proprietes.tempsArrivee = 0;
    proprietes.priorite = 0;
}

Processus::~Processus()
{

}

void Processus::set_tempsExecution(int valeur)
{
    tempsExecution = valeur;
}

void Processus::set_tempsArrivee(int valeur)
{
    proprietes.tempsArrivee = valeur;
}

void Processus::set_priorite(int valeur)
{
    proprietes.priorite = valeur;
}

int Processus::get_idProcessus()
{
    return idProcessus;
}

int Processus::get_tempsExecution()
{
    return tempsExecution;
}

int Processus::get_tempsArrivee()
{
    return proprietes.tempsArrivee;
}

int Processus::get_priorite()
{
    return proprietes.priorite;
}

int Processus::get_tempsRestant()
{
    return proprietes.tempsRestant;
}

