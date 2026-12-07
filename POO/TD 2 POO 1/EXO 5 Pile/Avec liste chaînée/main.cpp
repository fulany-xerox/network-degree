#include "pile.h"

int main()
{ Pile p,p1,p2;
    cout<<"\n"<<endl;
    p.empiler(2);
    p.empiler(8);
    p.empiler(1);
    p.empiler(5);
    p.empiler(4);
    p.empiler(24);


    p1.empiler(3);
    p1.empiler(4);

    p2.empiler(7);
    p2.empiler(1);
    p2.empiler(22);

    cout<<"La pile p:";
    p.afficher();

    p.depiler();
    p.afficher();

    p.empiler(11);
    p.afficher();
    cout<<"\n"<<endl;
    cout<<"La pile p1:"; p1.afficher();
    p1.depiler(); p1.depiler(); p1.depiler();
    cout<<"\n"<<endl;
    cout<<"Le sommet de la pile P est:"<<p.sommet()<<endl;
    cout<<"\n"<<endl;

    p1 = p2;
    cout<< "p1 après affectation p1 = p2 : ";
    p1.afficher();

    p.depiler();
    Pile p3(p);

    p3.afficher();

    int res= evaluer_expression("5 6 + 2*");

    cout<<"le resultat final est "<<res<<endl;


    cout<<"\n"<<endl;

    return 0;
}
