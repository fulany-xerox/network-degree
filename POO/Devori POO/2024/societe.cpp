#include "societe.h"

Societe::Societe(int l, int c){
    nbml=l;
    nbmc=c;
    V=new Voiture**[nbml];
    for(int i=0;i<nbml;i++){
        V[i]=new Voiture*[nbmc]; //Alouer les colonnes pour chq lign
        for(int j=0;j<nbmc;j++)
            V[i][j]=NULL;
    }
    cout<<"Appel du constructeur d'adress="<<this<<endl;
}

Societe::~Societe() {
    for (int i=0; i<nbml; i++) {
        for (int j=0; j<nbmc; j++) {
            if (V[i][j] != NULL) {
                delete V[i][j];  // Supprime la voiture
            }
        }
        delete[] V[i];  // Supprime la ligne
    }
    delete[] V;  // Supprime le tableau de lignes

    cout << "Appel du destructeur d'adresse = " << this << endl;
}
