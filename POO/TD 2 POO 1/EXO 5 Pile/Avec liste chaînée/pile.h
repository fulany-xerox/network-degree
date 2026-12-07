#ifndef PILE_H_INCLUDED
#define PILE_H_INCLUDED

#include <iostream>
#include <iomanip>

using namespace std;


struct Noeud{
    int val;
    Noeud* suivant;
};

class Pile{
private:
    Noeud* tete;
public:
    Pile();
    Pile(const Pile&);
    ~Pile();
    void empiler(int);
    void depiler();
    int sommet() const;
    bool est_vide() const;
    void afficher() const;
    Pile& operator=(const Pile& );
};
int evaluer_expression(const char* );
#endif
