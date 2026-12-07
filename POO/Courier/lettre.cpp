#include "lettre.hpp"

Lettre::Lettre(double p,string ad_des,string ad_dex,Format f,Expedition mode_exp): Courier(p,ad_des,ad_dex,mode_exp){
    cout<<"Appel du constructeur de Lettre d'adresse="<<this<<endl;
    format=f;
}
Lettre::~Lettre(){
    cout<<"Appel du destructeur de Lettre d'adresse="<<this<<endl;
}

ostream& Lettre::afficher(ostream& os){
    Courier::afficher(os);
    os<<"Format"<<(format==A3?"A3":"A4")<<endl;
    return os;
}

double Lettre::prix_timbre() const{
    double montant;
    if(exp==normal){
        if(format==A4)
            montant=250+1.0*(poids/1000);
        else
            montant=350+1.0*(poids/1000);
    }
    else{
        if(format==A4)
            montant=2*(250+1.0*(poids/1000));
        else
            montant=2*(350+1.0*(poids/1000));
    }
    return montant;
}
