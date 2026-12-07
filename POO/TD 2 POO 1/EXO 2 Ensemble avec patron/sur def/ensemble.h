#ifndef ENSEMBLE_H_INCLUDED
#define ENSEMBLE_H_INCLUDED
#include <iostream>

using namespace std;

template <class T>
class Ensemble {
private:
    int max;
    int card;
    int courant;
    T *element;

public:
    Ensemble(int);
    ~Ensemble();
    Ensemble(const Ensemble<T>&);

    int cardinal();

    Ensemble<T>& operator<<(const T&);
    Ensemble<T>& operator>>(const T&);
    int operator%(const T&);
    Ensemble<T>& operator=(const Ensemble<T>&);
    Ensemble<T> operator+(const Ensemble<T>&);
    Ensemble<T> operator*(const Ensemble<T>&);

    void init();
    bool existe();
    T prochain();

    void afficher() const;

};


template <class T>
Ensemble<T>::Ensemble(int taille) {
    max = taille;
    card = 0;
    courant = 0;
    element = new T[max];
}

template <class T>
Ensemble<T>::~Ensemble() {
    delete[] element;
}


template <class T>
Ensemble<T>::Ensemble(const Ensemble<T>& autre) {
    max = autre.max;
    card = autre.card;
    courant = 0;
    element = new T[max];

    for (int i = 0; i < card; i++) {
        element[i] = autre.element[i];
    }
}


template <class T>
int Ensemble<T>::cardinal() {
    return card;
}


template <class T>
int Ensemble<T>::operator%(const T& c) {
    for (int i = 0; i < card; i++) {
        if (element[i] == c) {
            return i;
        }
    }
    return -1;
}


template <class T>
Ensemble<T>& Ensemble<T>::operator<<(const T& e) {
    if (card == max) {
        cout << "Ensemble plein" << endl;
        return (*this);
    }

    if ((*this) % e != -1) { // je vérifie si l'élément existe déjà
        cout << "Cet élément est déjà dans l'ensemble" << endl;
        return (*this);
    }

    element[card] = e;
    card++;
    return (*this);
}


template <class T>
Ensemble<T>& Ensemble<T>::operator>>(const T& x) {
    int p = (*this) % x;

    if (p == -1) {
        cout << "Cet élément n'est pas dans l'ensemble" << endl;
        return *this;
    }


    for (int i = p; i < card - 1; i++) {
        element[i] = element[i + 1];
    }

    card--;
    return (*this);
}


template <class T>
Ensemble<T>& Ensemble<T>::operator=(const Ensemble<T>& e) {
    if (this == &e) {
        return *this;
    }

    delete[] element;

    max = e.max;
    card = e.card;
    courant = 0;
    element = new T[max];


    for (int i = 0; i < card; i++) {
        element[i] = e.element[i];
    }

    return *this;
}


template <class T>
Ensemble<T> Ensemble<T>::operator+(const Ensemble<T>& e) {
    Ensemble<T> ens(max + e.max);


    for (int i = 0; i < card; i++) {
        ens << element[i];
    }

    for (int i = 0; i < e.card; i++) {
        ens << e.element[i];
    }

    return ens;
}

template <class T>
Ensemble<T> Ensemble<T>::operator*(const Ensemble<T>& e) {
    Ensemble<T> inter(max < e.max ? max : e.max);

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

template <class T>
void Ensemble<T>::init() {
    courant = 0;
}

template <class T>
bool Ensemble<T>::existe() {
    return courant < card;
}


template <class T>
T Ensemble<T>::prochain() {
    if (courant < card) {
        return element[courant++];
    }
    return T(); // Valeur par défaut du type T
}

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

template <class T>
T somme(const Ensemble<T>& ens) {
    T sum = T();

    Ensemble<T> temp = ens;
    temp.init();
    while (temp.existe()) {
        sum += temp.prochain();
    }

    return sum;
}

#endif
