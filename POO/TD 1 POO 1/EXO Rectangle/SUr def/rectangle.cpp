#include "rectangle.h"

Rectangle::Rectangle(unsigned int L, unsigned int H ) {
    cout<<"Création d'objet rectangle d'adress= "<<this<<endl;
    Larg=L;
    Haut=H;
}
Rectangle::~Rectangle(){
    cout<<"Destruction d'un objet d'adress= "<<this<<endl;
}

unsigned int Rectangle::GetLargeur() const{
    return Larg;
}

unsigned int Rectangle::GetHauteur() const{
    return Haut;
}

unsigned int Rectangle::perimetre() const{
    return (Larg+Haut)*2;

}
unsigned int Rectangle::surface() const{
    return Larg*Haut;

}

void Rectangle::SetLargeur (unsigned int L ) {
    Larg=L;
}

void Rectangle::SetHauteur (unsigned int H) {
    Haut=H;
}

bool Rectangle::operator==(const Rectangle& r) const{
    return ((r.Larg==Larg)&&(r.Haut==Haut));
}



ostream& operator<<(ostream& sortie, const Rectangle& r) {
    sortie<<"La largeur est "<<r.Larg<< " et la hauteur est "<<r.Haut<<endl;
    return sortie;
}




void dessiner_rectangle(Rectangle &r)
{ int i,j;
    for(i=0;i<r.GetLargeur();i++)
        cout<<"     ";
    for(i=0;i<r.GetLargeur();i++)
        cout<<"--";
    cout<<endl;
    for(i=0;i<r.GetLargeur();i++)
        cout<<"     ";
    for(j=0;j<r.GetHauteur();j++)
    { cout<<"|";
        for(i=0;i<r.GetLargeur();i++)
            cout<<"     ";
        for(i=0;i<r.GetLargeur()-1;i++)
            cout<<"  ";
        cout<<"|";
        cout<<endl;
    }
    for(i=0;i<r.GetLargeur();i++)
        cout<<"--";
    cout<<endl;
}
