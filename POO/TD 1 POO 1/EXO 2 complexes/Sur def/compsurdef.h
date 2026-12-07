#ifndef COMPSURDEF_H_INCLUDED
#define COMPSURDEF_H_INCLUDED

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
    complexe operator+(const complexe&) const;
    complexe operator*(const complexe&) const;
    friend ostream& operator<<(ostream& , const complexe&) ;// pas de const parce qu'elle n'est pas membre de la class;
};


#endif
