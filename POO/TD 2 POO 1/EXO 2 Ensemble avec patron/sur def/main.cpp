#include "ensemble.h"
#include <iostream>


int main() {
    Ensemble<int> e(10);
    cout << "Ensemble e créé avec une capacité de 10 éléments" << endl;

    cout << "Ajout des éléments 2, 10, 3 à l'ensemble e:" << endl;
    e << 2 << 10 << 3;
    e.afficher();


    cout << "Somme des éléments de e: " << somme(e) << endl;

    cout << "Suppression des éléments 10 et 2:" << endl;
    e >> 10 >> 2;
    e.afficher();

    cout << "Somme des éléments après suppression: " << somme(e) << endl;

    cout << "Test de l'opérateur % (recherche):" << endl;
    cout << "Position de 3 dans e: " << (e % 3) << endl;
    cout << "Position de 5 dans e: " << (e % 5) << endl;

    cout << "Test du constructeur de copie:" << endl;
    Ensemble<int> e2(e);
    cout << "Ensemble e2 (copie de e):" << endl;
    e2.afficher();

    cout << "Test de l'opérateur d'affectation:" << endl;
    Ensemble<int> e3(5);
    e3 << 5 << 7;
    cout << "Ensemble e3 avant affectation:" << endl;
    e3.afficher();

    e3 = e;
    cout << "Ensemble e3 après affectation (e3 = e):" << endl;
    e3.afficher();

    cout << "Test de l'opérateur + (union):" << endl;
    Ensemble<int> e4(5);
    e4 << 3 << 4 << 5;
    cout << "Ensemble e4:" << endl;
    e4.afficher();

    Ensemble<int> e5 = e + e4;
    cout << "Ensemble e5 = e + e4 (union):" << endl;
    e5.afficher();
    cout << "Somme des éléments de e5: " << somme(e5) << endl;

    cout << "Test de l'opérateur * (intersection):" << endl;
    Ensemble<int> e6 = e * e4;
    cout << "Ensemble e6 = e * e4 (intersection):" << endl;
    e6.afficher();
    cout << "Somme des éléments de e6: " << somme(e6) << endl;

    return 0;
}






















/*Les templates en C++ sont différents des classes normales :
 *
 *    Pour les classes normales, la déclaration est dans le .h et l'implémentation dans le .cpp
 *    Pour les templates, la déclaration ET l'implémentation doivent être dans le .h (ou incluses par le .h)
 *  Pourquoi ?
 *
 Parce que le compilateur C++ ne génère le code template qu’au moment de l’instanciation, c’est-à-dire lorsqu’il connaît les types réels utilisés.
 S’il ne voit pas l’implémentation au moment de l’instanciation, il ne peut pas générer le code machine.*
 */
