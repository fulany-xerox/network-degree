#ifndef ENSEMBLE_H_INCLUDED
#define ENSEMBLE_H_INCLUDED
#include <iostream>

using namespace std;

class Ensemble {
private:
    int max;        // Taille maximale de l'ensemble
    int card;       // Nombre d'éléments actuels (cardinalité)
    int courant;    // Index pour l'itération (parcours)
    int *element;   // Tableau des éléments

public:
    Ensemble(int);              // Constructeur avec taille maximale
    ~Ensemble();                // Destructeur
    Ensemble(Ensemble&);        // Constructeur de copie

    int cardinal();             // Retourne la cardinalité de l'ensemble

    // Opérateurs
    Ensemble& operator<<(int);  // Ajoute un élément
    Ensemble& operator>>(int);  // Supprime un élément
    int operator%(int);         // Recherche un élément, retourne son index ou -1
    Ensemble& operator=(const Ensemble&); // Affectation
    Ensemble operator+(const Ensemble&);  // Union
    Ensemble operator*(const Ensemble&);  // Intersection

    // Fonctions de parcours
    void init();                // Initialise le parcours
    bool existe();              // Vérifie s'il reste des éléments à parcourir
    int prochain();             // Retourne le prochain élément

    int somme();                // Calcule la somme des éléments
    void afficher() const;      // Affiche l'ensemble
};

#endif
