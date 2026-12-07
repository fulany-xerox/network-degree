#include "ensemble.h"
// Constructeur avec taille maximale
template <class T>
Ensemble<T>::Ensemble(int taille) {
    max = taille;
    card = 0;
    courant = 0;
    element = new T[max];
}

// Destructeur
template <class T>
Ensemble<T>::~Ensemble() {
    delete[] element;
}

// Constructeur de copie
template <class T>
Ensemble<T>::Ensemble(const Ensemble<T>& autre) {
    max = autre.max;
    card = autre.card;
    courant = 0;
    element = new T[max];

    // Copie des éléments
    for (int i = 0; i < card; i++) {
        element[i] = autre.element[i];
    }
}

// Retourne la cardinalité de l'ensemble
template <class T>
int Ensemble<T>::cardinal() {
    return card;
}

// Recherche un élément, retourne son index ou -1
template <class T>
int Ensemble<T>::operator%(const T& c) {
    for (int i = 0; i < card; i++) {
        if (element[i] == c) {
            return i;
        }
    }
    return -1;
}

// Ajoute un élément
template <class T>
Ensemble<T>& Ensemble<T>::operator<<(const T& e) {
    if (card == max) {
        cout << "Ensemble plein" << endl;
        return (*this);
    }

    if ((*this) % e != -1) { // Si l'élément existe déjà
        cout << "Cet élément est déjà dans l'ensemble" << endl;
        return (*this);
    }

    element[card] = e;
    card++;
    return (*this);
}

// Supprime un élément
template <class T>
Ensemble<T>& Ensemble<T>::operator>>(const T& x) {
    int p = (*this) % x;

    if (p == -1) {
        cout << "Cet élément n'est pas dans l'ensemble" << endl;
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
template <class T>
Ensemble<T>& Ensemble<T>::operator=(const Ensemble<T>& e) {
    if (this == &e) {
        return *this; // Protection contre l'auto-affectation
    }

    delete[] element;

    max = e.max;
    card = e.card;
    courant = 0;
    element = new T[max];

    // Copie des éléments
    for (int i = 0; i < card; i++) {
        element[i] = e.element[i];
    }

    return *this;
}

// Union de deux ensembles
template <class T>
Ensemble<T> Ensemble<T>::operator+(const Ensemble<T>& e) {
    Ensemble<T> ens(max + e.max);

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
template <class T>
Ensemble<T> Ensemble<T>::operator*(const Ensemble<T>& e) {
    Ensemble<T> inter(max < e.max ? max : e.max);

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
template <class T>
void Ensemble<T>::init() {
    courant = 0;
}

// Vérifie s'il reste des éléments à parcourir
template <class T>
bool Ensemble<T>::existe() {
    return courant < card;
}

// Retourne le prochain élément
template <class T>
T Ensemble<T>::prochain() {
    if (courant < card) {
        return element[courant++];
    }
    return T(); // Valeur par défaut du type T
}

// Affiche l'ensemble
template <class T>
void Ensemble<T>::afficher() const {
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





































/*
template <class T>
T somme(const Ensemble<T>& ens) {
    T sum = T();

    Ensemble<T> temp = ens; // Copie pour ne pas modifier l'original
    temp.init();
    while (temp.existe()) {
        sum += temp.prochain();
    }

    return sum;
}
*/
