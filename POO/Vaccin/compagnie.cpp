#include "compagnie.hpp"

Compagnie::Compagnie(string n){
    nom=n;
    v=new Vaccin*[NMAX];
    if(v==NULL) exit(-1);
    for(int i=0;i<NMAX;i++)
        v[i]=NULL;
    cout<<"Appel du constructeur de compagnie"<<endl;
}

Compagnie::~Compagnie() {
    if(v){
    for(int i=0;i<NMAX;i++)
        if(v[i])
            delete v[i];
        else
            break;
    }
    delete v;
}


void Compagnie::afficher() const{
    if(v==NULL){
        cout<<"Compagnie vide"<<endl;
        return;
    }
    else{
        cout<<"Le nom"<<nom<<endl;
        for(int i=0;i<NMAX;i++)
        cout<<*v[i]<<endl;
    }
}


double Compagnie::cout_total() const{
    double montant=0;
    if(v==NULL)
        return montant;
    else{
        for(int i=0;i<NMAX;i++){
            if(v[i])
                montant=montant+ *v[i];
        }
    }
    return montant;
}
