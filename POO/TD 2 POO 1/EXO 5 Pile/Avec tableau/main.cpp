#include "pile.h"

int main()
{ Pile p(30),p1(25),p2(30),p3(30);
    cout<<"\n"<<endl;
    p.empiler(2);
    p.empiler(8);
    p.empiler(1);
    p.empiler(5);
    p.empiler(4);
    p.empiler(24);

    p1.empiler(3);
    p1.empiler(4);

    p2.empiler(11);
    p2.empiler(22);
    p2.empiler(33);

    cout<<"La pile p:";
    p.afficher();

    p.depiler();
    cout<<"\n"<<endl;
    cout<<"La pile p1:"; p1.afficher();
    p1.depiler(); p1.depiler(); p1.depiler();
    cout<<"\n"<<endl;
    cout<<"Le sommet de la pile P est:"<<p.get_sommet()<<endl;
    cout<<"\n"<<endl;

    Pile p4(p2);
    p4.afficher();

    p3=p;
    p3.afficher();



int res= evaluer_expression("5 6 + 2*");

 cout<<"le resultat final est "<<res<<endl;



 calculer_infixe("(5+6)*2");  // → 22
 calculer_infixe("5+6*2");    // → 17


    cout<<"\n"<<endl;

    return 0;
}














































/*Ce qui est garanti par C++ :
 *
 L es constructeurs sont appelés dans l’ordre de déclaration des objets (du haut vers le bas).                 *

 Les destructeurs sont appelés dans l’ordre inverse de création (du bas vers le haut) à la fin de leur portée.*/










/*int tab[MAX];
 i nt sommet = 0;                        *

 // Empiler manuellement
 tab[sommet++] = 3;
 tab[sommet++] = 5;
 tab[sommet++] = 2;

 afficher_pile_graphique(tab, sommet);

 // Dépiler
 sommet--;

 afficher_pile_graphique(tab, sommet);*/
