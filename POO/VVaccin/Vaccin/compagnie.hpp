#ifndef COMPAGNIE_HPP
#define COMPAGNIE_HPP
#include "delocalise.hpp"
#define NMAX 500
using namespace std;

class Compagnie{
private:
    string nom;
    Vaccin** v;
public:
    Compagnie(string);
    ~Compagnie();
    void ajout(Vaccin*);
    void afficher() const;
    double cout_total() const;
};


#endif
