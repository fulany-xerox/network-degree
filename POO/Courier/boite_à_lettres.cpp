#include "boite_à_lettres.hpp"

BAL::BAL(string n,double h, double v){
    nom=n;
    hauteur=h;
    volume=v;
    courier=new Courier*[MAX];
    if(courier==NULL) exit(-1);
    for(int i=0;i<MAX;i++){
        courier[i]=NULL;
    }
    cout<<"Appel du constructeur de boites à lettres d'adresse ="<<this<<endl;
}

BAL::~BAL() {
    for(int i=0;i<MAX;i++){
        if(courier[i]!=NULL)
            delete courier[i];
    }
    delete courier;
    cout<<"Appel du destructeur d'adresse ="<<this<<endl;
}

void BAL:: afficher() const{
    cout<<"Boite à lettres : nom"<<nom<<endl;
    cout<<"Hauteur: "<<hauteur<<endl;
    cout<<"Volume: "<<volume<<endl;
    for(int i=0;i<MAX;i++){
        if(courier[i]!=NULL){
            cout<<*courier[i]<<endl;
            cout<<"Le prix du timbre est: "<<courier[i]->prix_timbre()<<endl;
        }
    }
}

void BAL::ajouter(Courier* c) {
    double volumeOccupe = 0.0;

    // 1. Calcul du volume déjà occupé
    for (int i = 0; i < MAX; ++i) {
        if (courier[i] != NULL)
            volumeOccupe += courier[i]->getVolume();
    }

    // 2. Vérification du volume
    if (volumeOccupe + c->getVolume() > volume) {
        cout << "❌ Boîte pleine : volume insuffisant pour ajouter ce courrier." << endl;
        return;
    }

    // 3. Recherche d’un emplacement vide
    for (int i = 0; i < MAX; ++i) {
        if (courier[i] == NULL) {
            courier[i] = c;  // Ajout du courrier
            cout << "✅ Courrier ajouté avec succès." << endl;
            return;
        }
    }

    // 4. Si aucune case libre trouvée
    cout << "❌ Boîte pleine : nombre maximal de courriers atteint." << endl;
}

