#ifndef BOITE_A_LETTRES_HPP
#define BOITE_A_LETTRES_HPP
#include <iostream>
#include <iomanip>
#include <string>
#include "courier.hpp"
#define MAX 500
using namespace std;

class BAL{
private:
    string nom;
    double hauteur;
    double volume;
    Courier** courier;
public:
    BAL(string,double,double);
     ~BAL();
    void afficher () const;
    void ajouter(Courier*);
};

#endif
