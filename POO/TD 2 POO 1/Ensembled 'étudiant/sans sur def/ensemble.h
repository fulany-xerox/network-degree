#ifndef ENSEMBLE_H
#define ENSEMBLE_H
#include <iostream>
#include <string>
using namespace std;

struct Etudiant{
    string code;
    string nom;
    string prenom;
    string ufr;
    string date_naiss;
    string description;
};

class  Ensemble_Etu{
    Etudiant *Ens;
    int courant;
    int Max;
public:
    Ensemble_Etu(int);
    Ensemble_Etu(const Ensemble_Etu&);
    ~Ensemble_Etu();
    int cardinal();
    void ajout(const string&, const string&, const string&, const string&, const string&, const string&);
    void suprimer(const string& code);
    bool contient(const string& code);
    Ensemble_Etu& operator=(const Ensemble_Etu&);
    void afficher() const;
};

#endif
