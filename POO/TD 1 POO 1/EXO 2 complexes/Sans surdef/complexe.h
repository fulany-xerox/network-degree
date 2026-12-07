#ifndef COMPLEXE_H_INCLUDED
#define COMPLEXE_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <math.h>
using namespace std;


class complexe{
private:
    double x;
    double y;

public:
    complexe(double=0, double=0);
    double reelle() const;
    double imaginaire() const;
    double module() const;
    complexe ajouter(const complexe&) const;
    complexe multiplier(const complexe&) const;
    void afficher() const;
};


#endif
