#ifndef ENSEMBLE_H
#define ENSEMBLE_H
#include <iostream>
#include <string>
using namespace std;

struct Etudiant {
    string universite;
    string code;
    string nom;
    string prenom;
    string ufr;
    string date_naiss;
    string description;
    string adress_mail;
    string date_delivrance;
    string INE;
    string annee_academique;
    string filiere;
    string type_de_filiere;
    string nationalite;
    string crous;
    string important;
};

class Ensemble_Etu {
    Etudiant *Ens;
    int courant;
    int Max;
public:
    Ensemble_Etu(int);
    Ensemble_Etu(const Ensemble_Etu&);
    ~Ensemble_Etu();
    int cardinal() const;


    Ensemble_Etu& operator<<(const Etudiant& e);
    Ensemble_Etu& operator>>(const string& code);
    int operator%(const string& code) const;
    Ensemble_Etu operator+(const Ensemble_Etu& e) const;
    Ensemble_Etu operator*(const Ensemble_Etu& e) const;
    Ensemble_Etu& operator=(const Ensemble_Etu& e);


    void ajout(const string&, const string&, const string&, const string&, const string&, const string&,const string&,const string&,const string&,const string&,const string&,const string&,const string&,const string&,const string&,const string&);
    void suprimer(const string& code);
    bool contient(const string& code) const;


    int somme(const string& ufr) const;


    void afficher() const;


    void init();
    bool existe() const;
    Etudiant prochain();
};


ostream& operator<<(ostream& os, const Etudiant& e);

#endif
