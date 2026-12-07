#ifndef VACCIN_HPP
#define VACCIN_HPP
#include <iostream>
#include <string>

using namespace std;


enum Fabrication{
    standard,
    Hightech
};
class Vaccin {
protected:
    string nom;
    double volume;
    int nb_dose;
    Fabrication fab;
public:
    Vaccin(string,int,double,Fabrication=standard);
    virtual ~Vaccin();
    virtual ostream& afficher(ostream&);
    friend ostream& operator<<(ostream& , Vaccin& );
    virtual double cout_production() const;
    double conditionnement() const;
    double fabrication() const;
};




#endif
