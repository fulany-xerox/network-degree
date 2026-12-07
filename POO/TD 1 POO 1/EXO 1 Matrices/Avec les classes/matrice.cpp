#include "matrice.h"

matrice::matrice(int l, int c) {
    nb_lignes = l;
    nb_colonnes = c;
    elements = nullptr;

    if (nb_lignes > 0 && nb_colonnes > 0) {
        elements = new float*[nb_lignes];
        for (int i = 0; i < nb_lignes; i++) {
            elements[i] = new float[nb_colonnes];
            for (int j = 0; j < nb_colonnes; j++)
                elements[i][j] = 0.0;
        }
    }
}

matrice::~matrice() {
    if (elements) {
        for (int i = 0; i < nb_lignes; i++) {
            delete[] elements[i];  // delete[] pour un tableau
        }
        delete[] elements;          // delete[] aussi pour le tableau de pointeurs
    }
}




void matrice::afficher_matrice() const{
    for(int i=0;i<nb_lignes;i++){
        cout<<endl;
        for(int j=0;j<nb_colonnes;j++){
            for (int j = 0; j < nb_colonnes; j++)
                cout << elements[i][j] << "\t";
                cout << endl;
        }
    }
}


matrice matrice::transpose_matrice() const{
    matrice T(nb_lignes,nb_colonnes);
    for(int i=0;i<nb_lignes;i++){
        for(int j=0;j<nb_colonnes;j++){
            T.elements[i][j]=elements[j][i];
        }
    }
    return T;
}


matrice matrice::matrice_produit(const matrice& m1 )const{
    if(nb_colonnes!=nb_lignes){
        cerr << "Erreur: dimensions incompatibles pour le produit !" << endl;
        exit(1);
    }
    matrice P(nb_lignes,m1.nb_colonnes);
    for(int k=0;k<nb_lignes;k++)  //l’indice de ligne de la matrice m1
        for(int i=0;i<m1.nb_colonnes;i++) //l’indice de colonne de la matrice m2
            for(int j=0;j<nb_lignes;j++) //l’indice courant utilisé pour faire la somme
                P.elements[k][i]+=m1.elements[k][j]*elements[j][i];// C[i][j]=k=0∑m−1​ A[i][k]⋅B[k][j]
                return P;
}


void matrice::set_element(int i, int j, float valeur) {
    if (i >= 0 && i < nb_lignes && j >= 0 && j < nb_colonnes) {
        elements[i][j] = valeur;  // On assigne la valeur à la position (i, j)
    } else {
        cerr << "Erreur: indices hors limites." << endl;
    }
}

int matrice::get_nb_lignes() const{
 return nb_lignes;
}

int matrice::get_nb_colonnes()const {
return nb_colonnes;
}







