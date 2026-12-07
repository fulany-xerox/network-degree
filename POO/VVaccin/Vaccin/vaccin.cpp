#include "vaccin.hpp"

Vaccin::Vaccin(string n, int nb, double v, Fabrication f){
    nom=n;
    nb_dose=nb;
    volume=v;
    fab=f;
    cout<<"Appel du constructeur de Vaccin"<<this<<endl;
}

Vaccin::~Vaccin(){
    cout<<"Appel du destructeur d'adresse"<<this<<endl;
}


ostream& Vaccin::afficher(ostream& os){
    os<<"Le nom"<<nom<<endl;
    os<<"Le volume"<<volume<<endl;
    os<<"Le nombre de dose"<<nb_dose<<endl;
    os<<"Fabrication"<<(fab==standard?"standard":"Hightech")<<endl;
    return os;
}

ostream& operator<<(ostream& os,Vaccin& v ){
    return v.afficher(os);
}

double Vaccin::conditionnement() const{
    return volume*nb_dose*0.5;
}

double Vaccin::fabrication() const{
    double cout=volume*nb_dose*1.5;
    if(fab==Hightech)
        return cout+cout*0.5;
    else
        return cout;
}

double Vaccin::cout_production() const{
    return this->conditionnement() + this->fabrication();
}
