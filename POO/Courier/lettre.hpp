#ifndef LETTRE_HPP
#define LETTRE_HPP
#include "courier.hpp"

class Lettre: public Courier{
private:
    Format format;
public:
    Lettre(double,string,string,Format=A3,Expedition=normal);
    ~Lettre();
    ostream& afficher(ostream&);
    double prix_timbre() const;

};


#endif
