#include "ensemble.h"
#include <iostream>

// Constructeur avec taille maximale
Ensemble::Ensemble(int taille) {
    cout<<"Appel du Constructeur d'adress="<<this<<endl;
    max = taille;
    card = 0;
    courant = 0;
    element = new int[max];
}

// Destructeur
Ensemble::~Ensemble() {
    cout<<"Appel du destructeur d'adress="<<this<<endl;
    delete[] element;
}

// Constructeur de copie
Ensemble::Ensemble(Ensemble& autre) {
    cout<<"Appel du Constructeur de recopie d'adress="<<this<<endl;
    max = autre.max;
    card = autre.card;
    courant = 0;
    element = new int[max];

    // Copie des éléments
    for (int i = 0; i < card; i++) {
        element[i] = autre.element[i];
    }
}

// Retourne la cardinalité de l'ensemble
int Ensemble::cardinal() {
    return card;
}

// Recherche un élément, retourne son index ou -1
int Ensemble::operator%(int c) {
    for (int i = 0; i < card; i++) {
        if (element[i] == c) {
            return i;
        }
    }
    return -1;
}

// Ajoute un élément
Ensemble& Ensemble::operator<<(int e) {
    if (card == max) {
        cout << "Ensemble plein" << endl;
        return (*this);
    }

    if ((*this) % e != -1) { // Si l'élément existe déjà
        cout << e << " est déjà dans l'ensemble" << endl;
        return (*this);
    }

    element[card] = e;
    card++;
    return (*this);
}

// Supprime un élément
Ensemble& Ensemble::operator>>(int x) {
    int p = (*this) % x;

    if (p == -1) {
        cout << x << " n'est pas dans l'ensemble" << endl;
        return *this;
    }

    // Décalage des éléments
    for (int i = p; i < card - 1; i++) {
        element[i] = element[i + 1];
    }

    card--;
    return (*this);
}

// Opérateur d'affectation
Ensemble& Ensemble::operator=(const Ensemble& e) {
    if (this == &e) {
        return *this; // Protection contre l'auto-affectation
    }

    delete[] element;

    max = e.max;
    card = e.card;
    courant = 0;
    element = new int[max];

    // Copie des éléments
    for (int i = 0; i < card; i++) {
        element[i] = e.element[i];
    }

    return *this;
}

// Union de deux ensembles
Ensemble Ensemble::operator+(const Ensemble& e) {
    Ensemble ens(max + e.max);

    // Copie des éléments du premier ensemble
    for (int i = 0; i < card; i++) {
        ens << element[i];
    }

    // Ajout des éléments du deuxième ensemble (sans doublons grâce à <<)
    for (int i = 0; i < e.card; i++) {
        ens << e.element[i];
    }

    return ens;
}

// Intersection de deux ensembles
Ensemble Ensemble::operator*(const Ensemble& e) {
    Ensemble inter(max < e.max ? max : e.max);

    // Recherche des éléments communs
    for (int i = 0; i < card; i++) {
        for (int j = 0; j < e.card; j++) {
            if (element[i] == e.element[j]) {
                inter << element[i];
                break;
            }
        }
    }

    return inter;
}

// Initialise le parcours
void Ensemble::init() {
    courant = 0;
}

// Vérifie s'il reste des éléments à parcourir
bool Ensemble::existe() {
    return courant < card;
}

// Retourne le prochain élément
int Ensemble::prochain() {
    if (courant < card) {
        return element[courant++];
    }
    return 0; // Valeur par défaut si plus d'éléments
}

// Calcule la somme des éléments
int Ensemble::somme() {
    int sum = 0;

    init();
    while (existe()) {
        sum += prochain();
    }

    return sum;
}

// Affiche l'ensemble
void Ensemble::afficher() const {
    cout << "Ensemble: { ";
    for (int i = 0; i < card; i++) {
        cout << element[i];
        if (i < card - 1) {
            cout << ", ";
        }
    }
    cout << " }" << endl;
    cout << "Cardinalité: " << card << endl;
}
















