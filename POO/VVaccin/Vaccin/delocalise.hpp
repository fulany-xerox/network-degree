#ifndef DELOCALISE_HPP
#define DELOCALISE_HPP
#include "vaccin.hpp"
using namespace std;


class Delocalise:public Vaccin{
private:
    bool del;
public:
    Delocalise(string, int,double , bool, Fabrication);
    ~Delocalise();
    ostream& afficher(ostream&);
    double cout_production() const;

};









#endif
