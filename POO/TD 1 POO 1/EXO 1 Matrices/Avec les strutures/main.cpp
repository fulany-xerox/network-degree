#include "matrice.h"
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    Matrice *m = creer_matrice(4, 4);

    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++)
            m->elements[i][j] = i + 2 * j;

    cout << "La Matrice :" << endl;
    afficher_matrice(m);

    cout << "Sa transposée :" << endl;
    Matrice *Tr =NULL;
    Tr=transpose_matrice(m);
    afficher_matrice(Tr);

    Matrice *mp = matrice_produit(m, Tr);
    cout << "Produit m * transpose(m) :" << endl;
    afficher_matrice(mp);

    // Libération mémoire
    detruire_matrice(m);
    detruire_matrice(Tr);
    detruire_matrice(mp);

    return 0;
}
