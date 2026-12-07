#include "rectangle.h"
using namespace std;

int main(){

    Rectangle r(4,2), r1(4,2), r2(5,2);

    cout<<endl;
    cout<<"========================================"<<endl;

    cout<<"La largeur de r= "<<r.GetLargeur()<<endl;
    cout<<"Sa hauteur= "<<r.GetHauteur()<<endl;

    cout<<"Son périmètre= "<<r.perimetre()<<endl;
    cout<<"Sa surface= "<<r.surface()<<endl;

    r1.SetLargeur(6);
    cout<<r1;
    r2.SetHauteur(3);
    cout<<r2;

    if(r1==r2)
        cout<<"r1=r2"<<endl;
    else
        cout<<"r1!=r2"<<endl;
    cout<<endl;


    dessiner_rectangle(r1);

    /*cout<<endl;

    dessiner_rectangle(r2);

    cout<<endl;

    dessiner_rectangle(r);*/

    cout<<endl;
    cout<<"========================================"<<endl;




    return 0;
}
