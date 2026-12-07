#include <iostream>
#include "site.h"
using namespace std;

int main() {
    document d1;
    d1.setTitre((char*)"Document A");
    d1.ajouterMotCle(0, (char*)"culture");
    d1.ajouterMotCle(1, (char*)"histoire");

    document d2;
    d2.setTitre((char*)"Document B");
    d2.ajouterMotCle(0, (char*)"technologie");

    site s1;
    s1.ajouter(d1);
    s1.ajouter(d2);

    cout << "=== Site original ===" << endl;
    s1.afficher();

    cout << "\n=== Recherche du mot 'culture' ===" << endl;
    s1.rechercher((char*)"culture");

    // Test de copie
    site s2 = s1;  // constructeur de copie
    cout << "\n=== Copie de site (s2) ===" << endl;
    s2.afficher();

    // Suppression d'un document
    s2.supprimer(0);
    cout << "\n=== Après suppression d'un document dans s2 ===" << endl;
    s2.afficher();

    cout << "\n=== Site original inchangé ===" << endl;
    s1.afficher();


    s1.afficher();
    return 0;
}
