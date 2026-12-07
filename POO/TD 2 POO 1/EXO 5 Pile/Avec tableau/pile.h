#ifndef PILE_H_INCLUDED
#define PILE_H_INCLUDED

#include <iostream>
#include <iomanip>
using namespace std;

class Pile {
private:
    int *tab;
    int sommet;
    int MAX;
public:
    Pile(int);
    Pile(Pile&);
    ~Pile();
    void empiler(int);
    void depiler();
    int get_sommet() const;
    bool est_vide() const;
    void afficher();
    Pile& operator=( Pile&);
};
 int evaluer_expression(const char* expr);
 string infixeVersPostfixe(const char* expr);
 int calculer_infixe(const char* expr_infixe);
 bool estOp(char c);
 int priorite(char op);
#endif
