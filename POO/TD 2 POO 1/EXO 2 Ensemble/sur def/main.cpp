#include "ensemble.h"
#include <iostream>

int main() {
    Ensemble e(10);
    cout << "Ensemble e créé avec une capacité de 10 éléments" << endl;

    // Ajout d'éléments
    cout << "Ajout des éléments 2, 10, 3 à l'ensemble e:" << endl;
    e << 2 << 10 << 3;
    e.afficher();


    cout << "Somme des éléments de e: " << e.somme() << endl;
    e.afficher();


    cout << "Suppression des éléments 10 et 2:" << endl;
    e >> 10 >> 2;
    e.afficher();
    cout << "Somme des éléments après suppression: " << e.somme() << endl;


    cout << "Test de l'opérateur % (recherche):" << endl;
    cout << "Position de 3 dans e: " << (e % 3) << endl;
    cout << "Position de 5 dans e: " << (e % 5) << endl;


    cout << "Test du constructeur de copie:" << endl;
    Ensemble e2(e);
    cout << "Ensemble e2 (copie de e):" << endl;
    e2.afficher();

    // Test de l'opérateur d'affectation
    cout << "Test de l'opérateur d'affectation:" << endl;
    Ensemble e3(5);
    e3 << 5 << 7;
    cout << "Ensemble e3 avant affectation:" << endl;
    e3.afficher();

    e3 = e;
    cout << "Ensemble e3 après affectation (e3 = e):" << endl;
    e3.afficher();

    // Test de l'union
    cout << "Test de l'opérateur + (union):" << endl;
    Ensemble e4(5);
    e4 << 3 << 4 << 5;
    cout << "Ensemble e4:" << endl;
    e4.afficher();

    Ensemble e5 = e + e4;
    cout << "Ensemble e5 = e + e4 (union):" << endl;
    e5.afficher();
    cout << "Somme des éléments de e5: " << e5.somme() << endl;

    // Test de l'intersection
    cout << "Test de l'opérateur * (intersection):" << endl;
    Ensemble e6 = e * e4;
    cout << "Ensemble e6 = e * e4 (intersection):" << endl;
    e6.afficher();
    cout << "Somme des éléments de e6: " << e6.somme() << endl;

    // Test des fonctions de parcours
    cout << "Test des fonctions de parcours:" << endl;
    Ensemble e7(10);
    e7 << 1 << 2 << 3 << 4 << 5;
    cout << "Ensemble e7:" << endl;
    e7.afficher();

    cout << "Parcours manuel de e7:" << endl;
    e7.init();
    while (e7.existe()) {
        cout << "Élément: " << e7.prochain() << endl;
    }

    // Vérification que le parcours n'a pas modifié l'ensemble
    e7.afficher();

    return 0;
}
