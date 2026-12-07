#ifndef COLIS_HPP
#define COLIS_HPP
#include "courier.hpp"

class Colis: public Courier{
private:
    double volume;
public:
    Colis(double,string,string,double,Expedition=normal);
    ~Colis();
    ostream& afficher(ostream&);
    double prix_timbre() const;
};


#endif
