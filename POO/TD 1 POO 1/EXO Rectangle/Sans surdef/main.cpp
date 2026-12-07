#include "rectangle.h"
using namespace std;

int main(){

    Rectangle r(7,2), r1(4,2), r2(5,2), r3(4,2);

    cout<<endl;
    cout<<"========================================"<<endl;


    cout<<"La largeur de r= "<<r.GetLargeur()<<endl;
    cout<<"Sa hauteur est= "<<r.GetHauteur()<<endl;


    cout<<"Son périmètre= "<<r.perimetre()<<endl;

    cout<<"Sa surface= "<<r.surface()<<endl;

    r1.SetLargeur(5);

    r1.afficher();

    r2.SetHauteur(3);

    r2.afficher();

    if(r1.Compare(r3))
        cout<<"r1=r2"<<endl;
    else
        cout<<"r1!=r2"<<endl;
    cout<<endl;

    dessiner_rectangle(r1);

    cout<<endl;
    cout<<"========================================"<<endl;




    return 0;
}
