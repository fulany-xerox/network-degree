#ifndef COURIER_HPP
#define COURIER_HPP

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Expedition {
    express,
    normal
};

enum Format {
    A3,
    A4
};

class Courier{
    protected:
        double poids;
        Expedition exp;
        string adresse_destination;
        string adresse_expedition;
    public:
        Courier(double,string,string,Expedition=normal); // si dans l'annexe est saisi express on mets par defaut normal
        virtual ~Courier();
        virtual ostream& afficher(ostream&);
        friend ostream& operator<<(ostream& , Courier&);
        virtual double prix_timbre() const;
};

#endif
