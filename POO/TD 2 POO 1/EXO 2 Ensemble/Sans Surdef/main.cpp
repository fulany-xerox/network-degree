#include "ensemble.h"
#include <iostream>

int main() {

    bool p;
    Ensemble E(5);
    Ensemble E1(5);
    E.afficher();
    cout<<"\nle cardinal est :  "<<E.cardinal();
    E.ajouter(2);

    cout<<"\nle cardinal est :  "<<E.cardinal();
    E.afficher();
    E.ajouter(3);

    p=E1.contient(3);
    if(p)
        cout<<"L'élément est dedans\n";
    else
        cout<<"L'élément n'est pas dedans\n";




    E.afficher();
    E.ajouter(5);

    E.afficher();

    E.afficher();


    return 0;
}
