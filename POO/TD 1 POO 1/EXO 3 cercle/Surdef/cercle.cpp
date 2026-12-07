#include "cercle.h"

cercle::cercle(unsigned int x, unsigned int y, unsigned int r){
    cout<<"Appel du constructeur d'adress= " <<this<<endl;
    c.a=x;
    c.b=y;
    rayon=r;
}

cercle::~cercle(){
    cout<<"Appel du destructeur d'adress= " <<this<<endl;
}

unsigned int cercle::GetRayon() const{
    return rayon;
}

centre cercle::GetCentre() const{
    return c;
}

unsigned int cercle::perimetre() const {
    return 2*pi*rayon;
}

float cercle::surface() const{
    return pi*rayon*rayon;
}

void cercle::setRayon(unsigned int m_r){
    rayon=m_r;
}

void cercle::setCentre(centre c1 ) {
    c.a=c1.a;
    c.b=c1.b;
}

bool cercle::operator==(const cercle& c1) const
{
    return((rayon==c1.rayon)&&(c.a==c1.c.a && c.b==c1.c.b));
}


ostream& operator<<(ostream& sortie, cercle& C){
    sortie<<"Le cercle ("<<C.c.a<<","<<C.c.a<<") et de rayon "<<C.rayon<<endl;
    return sortie;
}





