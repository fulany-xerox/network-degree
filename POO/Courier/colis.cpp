 #include "colis.hpp"

Colis::Colis(double p,string desti,string dexpe,double v,Expedition mode_exp):Courier(p,desti,dexpe,mode_exp){
    cout<<"Appel du constructeur de Colis d'adresse="<<this<<endl;
    volume=v;
}

Colis::~Colis() {
    cout<<"Appel du destructeur de Lettre d'adresse="<<this<<endl;
}

double Colis::prix_timbre() const{
    double montant;
    if(exp==normal){
        montant=0.25*volume + poids*1.0;
    }
    else
        montant=2*(0.25*volume + poids*1.0);
    return montant;
}

ostream& Colis::afficher(ostream& os){
    Courier::afficher(os);
    os<<"Volume:"<<volume<<endl;
    return os;
}
