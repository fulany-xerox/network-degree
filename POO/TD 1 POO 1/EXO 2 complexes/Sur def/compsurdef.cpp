#include "compsurdef.h"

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

complexe complexe::operator+(const complexe& c) const{
    complexe ca;
    ca.x=x + c.x;
    ca.y=y + c.y;
    return ca;
}


complexe complexe::operator*(const complexe& c) const{
    complexe cm;
    cm.x=x*c.x - y*c.y;
    cm.y=x*c.y + y*c.x;
    return cm;
}


ostream& operator<<(ostream& sortie, const complexe& c){

    sortie<<c.reelle()<<"+"<<c.imaginaire()<<"i"<<endl;
    return sortie;
}
