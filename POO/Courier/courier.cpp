#include "courier.hpp"

Courier::Courier(double p,string desti,string dexpe,Expedition mode_exp) {
    cout<<"Appel du constructeur de courier d'adresse="<<this<<endl;
    poids=p;
    exp=mode_exp;
    adresse_destination=desti;
    adresse_expedition=dexpe;

}

Courier::~Courier() {
    cout<<"Appel du destructeur de courier d'adresse="<<this<<endl;
}

ostream& Courier::afficher(ostream& os){
    os<<"Poids: "<<poids<<endl;
    os<<"Expedition :"<<(exp==normal?"normal":"express")<<endl;
    os<<"Adresse de destination :"<<adresse_destination<<endl;
    os<<"Adresse d'expedition :"<<adresse_expedition<<endl;
    return os;
}

ostream& operator<<(ostream& os, Courier& c) {
    return c.afficher(os);
}

double Courier::prix_timbre() const{
    int p=0.0;
    return p; // pour éviter davoir une classe abstraite car on a créé une instance de la classe à l'annexe
}











