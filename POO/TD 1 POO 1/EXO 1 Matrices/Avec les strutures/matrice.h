#ifndef MATRICE_H_INCLUDED
#define MATRICE_H_INCLUDED
#include <iostream>
#include <iomanip>

using namespace std;
struct Matrice{
    int nb_lignes;
    int nb_colonnes;
    float **elements;
};

Matrice *creer_matrice(int , int);
void detruire_matrice(Matrice *);
void afficher_matrice(Matrice *);
Matrice *transpose_matrice(Matrice *);
Matrice *matrice_produit(Matrice *, Matrice *);
void *erreur();


#endif
