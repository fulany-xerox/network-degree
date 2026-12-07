#include "complexe.h"

complexe::complexe(double r, double im){
    x=r;
    y=im;
}

double complexe::reelle() const {
    return x;
}

double complexe::imaginaire() const {
    return y;
}

double complexe::module() const {
    double m=sqrt(pow(x,2)+pow(y,2));
    return m;
}

complexe complexe::ajouter(const complexe& c) const{
    complexe ca(x+c.x,y+c.y);
    return ca;
}


complexe complexe::multiplier(const complexe& c) const{
    complexe cm(x*c.x - y*c.y,x*c.y + y*c.x);
    return cm;
}


void complexe::afficher() const{
    cout<<x<< "+" <<y<< "i" <<endl;
}

