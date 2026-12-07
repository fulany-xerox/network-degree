#include "matrice.h"


void *erreur(){
    cerr<<"Erreur d'allocation de mémoire"<<endl;
    return nullptr;
}


Matrice *creer_matrice(int nb_l, int nb_c){
    if (nb_l <= 0 || nb_c <= 0) {
        cerr << "Erreur : dimensions invalides nb_l = " << nb_l << ", nb_c = " << nb_c << endl;
        return nullptr;
    }
    Matrice *M= new Matrice;
    if(!M)
        erreur();
    M->elements=new float*[nb_l];
    if(!M->elements)
        erreur();
    for(int i=0;i<nb_l;i++){
        M->elements[i]=new float[nb_c];
        if(!M->elements[i])
            erreur();
    }

    for(int i=0;i<nb_l;i++){
        for(int j=0;j<nb_c;j++){
            M->elements[i][j]=0.0;
            M->nb_lignes=nb_l;
            M->nb_colonnes=nb_c;
        }
    }
    return M;
}

void detruire_matrice(Matrice *M){
    if(M){
        if(M->elements)
            for(int i=0;i<M->nb_lignes;i++)
                delete M->elements[i];
        delete M->elements;

    }
    delete M;
}



void afficher_matrice(Matrice *M){
    for(int i=0;i<M->nb_lignes;i++){
        cout<<endl;
        for(int j=0;j<M->nb_colonnes;j++){
            cout<<M->elements[i][j]<<"   ";
        }
    }
}


Matrice *transpose_matrice(Matrice *M){
    Matrice *T=creer_matrice(T->nb_lignes,T->nb_colonnes);
    if(!T) erreur();
    for(int i=0;i<M->nb_lignes;i++){
        for(int j=0;j<M->nb_colonnes;j++){
        T->elements[i][j]=M->elements[j][i];
        }
    }
    return T;
}


Matrice *matrice_produit(Matrice *M1, Matrice *M2){
 if(M1->nb_colonnes!=M2->nb_lignes){
     cout<<"Produit impossible"<<endl;
     return NULL;
    }
    Matrice *P=creer_matrice(M1->nb_lignes,M2->nb_colonnes);
    for(int k=0;k<M1->nb_lignes;k++)  //l’indice de ligne de la matrice m1
        for(int i=0;i<M2->nb_colonnes;i++) //l’indice de colonne de la matrice m2
            for(int j=0;j<M2->nb_lignes;j++) //l’indice courant utilisé pour faire la somme
                P->elements[k][i]+=M1->elements[k][j]*M2->elements[j][i];// C[i][j]=k=0∑m−1​ A[i][k]⋅B[k][j]
    return P;
 }












