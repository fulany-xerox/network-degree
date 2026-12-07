#include "matrice.h"
#include <iostream>
using namespace std;

int main() {
    // Créer une matrice 4x4
    matrice m(4, 4);

    // Remplir la matrice
    for (int i = 0; i < m.get_nb_lignes(); i++) {
        for (int j = 0; j < m.get_nb_colonnes(); j++) {
            m.set_element(i, j, i + 2 * j);
        }
    }

    cout << "Matrice originale :" << endl;
    m.afficher_matrice();

    // Transposer la matrice
    matrice t = m.transpose_matrice();

    cout << "Transposée de la matrice :" << endl;
    t.afficher_matrice();

    // Produit de la matrice et de sa transposée
    matrice p = m.matrice_produit(t);

    cout << "Produit de la matrice et de sa transposée :" << endl;
    p.afficher_matrice();

    return 0;  // Pas de delete à faire, tout est géré automatiquement !
}
