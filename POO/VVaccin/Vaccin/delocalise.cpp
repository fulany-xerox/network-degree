#include "delocalise.hpp"

Delocalise::Delocalise(string n , int nb,double v, bool b , Fabrication f):Vaccin(n,nb,v,f){
    del=b;
    cout<<"Appel du constructeur de delocalise"<<endl;
}

Delocalise::~Delocalise() {
    cout<<"Appel du destructeur de Delocalise"<<endl;
}

ostream& Delocalise::afficher(ostream& os){
    Vaccin::afficher(os);
    os<<"Delocalisation "<<(del==true?"frontalier":"non frontalier")<<endl;
    return os;
}

double Delocalise::cout_production() const{
    double c=Vaccin::cout_production();
    if(del==true)
        c=c-c*0.2;
    else
        c=c/2;
    return c;
}
