#include "boite_à_lettres.hpp"
#include "courier.hpp"
#include "lettre.hpp"
#include "colis.hpp"

int main(){

    Courier c1(12,"ad1","ad2",express);
    Courier c2(13,"ad3","ad4");
    cout<<c1<<endl;
    cout<<c2<<endl;

    Lettre l1(13,"ad3","ad4");
    cout<<l1.prix_timbre()<<endl;
    cout<<l1<<endl;

    BAL b("EXPEDITIF",300.0, 150.0);
    b.ajouter(&c1);
    b.ajouter(&c2);

    b.ajouter(&l1);
    b.afficher();



    return 0;
}
