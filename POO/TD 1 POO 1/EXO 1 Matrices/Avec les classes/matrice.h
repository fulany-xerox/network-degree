#ifndef MATRICE_H_INCLUDED
#define MATRICE_H_INCLUDED
#include <iostream>
#include <iomanip>

using namespace std;
class matrice{
private:
    int nb_lignes;
    int nb_colonnes;
    float **elements;

public:
    matrice(int=0,int=0);
    ~matrice();
    void afficher_matrice() const;
    matrice transpose_matrice() const;
    matrice matrice_produit(const matrice&) const; /*s'il y a matrice* Ça veut dire que la fonction retourne un pointeur(matrice*)vers une nvl mat créée avec new.on dois gérer l'allocdyn new etlibérer la mémoire nous-mm(delete).La fct retourne directement un objet matrice(pas un pointeur).Pas besoin de new ni de delete, car la mémoire est automatiquement gérée*/
    void set_element(int , int , float);
    int get_nb_lignes() const ;
    int get_nb_colonnes() const;

};

#endif
