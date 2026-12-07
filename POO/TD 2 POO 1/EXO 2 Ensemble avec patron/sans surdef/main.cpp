
#include"ensemble.cpp"

using namespace std;

ensemble<int> f(ensemble<int> e)
{
    ensemble e3(e);
    return e3;
}

int main()
{ ensemble<int> e1,  e2;

    e1.ajouter(3);
    e1.ajouter(4);
    e1.ajouter(2);
    e1.afficher();

    e2.ajouter(6);
    e2.ajouter(5);
    e2.afficher();

    cout<<"la taille de e2: "<<e2.cardinal()<<endl;
    e1.supprimer(7);
    e1.supprimer(4);
    e1.afficher();
    e1.ajouter(8);
    e1.afficher();

    f(e1);

    return 0;
}
