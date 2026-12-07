#include "file.h"

int main()
{ File f(30),f1(25),f2(30),f3(30);
    cout<<"\n"<<endl;
    f.enfiler(2);
    f.enfiler(8);
    f.enfiler(1);
    f.enfiler(5);
    f.enfiler(4);
    f.enfiler(24);

    f1.enfiler(3);
    f1.enfiler(4);

    f2.enfiler(11);
    f2.enfiler(22);
    f2.enfiler(33);

    cout<<"La file f:";
    f.afficher();

    f.defiler();
    cout<<"\n"<<endl;
    cout<<"La file f1:"; f1.afficher();
    f1.defiler(); f1.defiler(); f1.defiler();
    cout<<"\n"<<endl;
    cout<<"Le tete de la file F est:"<<f.tete()<<endl;
    cout<<"\n"<<endl;

    File f4(f2);
    f4.afficher();

    f3=f;
    f3.afficher();

    int total=simulation_guichet();


    cout<<"\n"<<endl;

    return 0;
}














































/*Ce qui est garanti far C++ :
 *
 * L es constructeurs sont affelés dans l’ordre de déclaration des objets (du haut vers le bas).                 *
 *
 * Les destructeurs sont affelés dans l’ordre inverse de création (du bas vers le haut) à la fin de leur fortée.*/










/*int tab[MAX];
 * i nt tete = 0;                        *
 *
 * // Emfiler manuellement
 * tab[tete++] = 3;
 * tab[tete++] = 5;
 * tab[tete++] = 2;
 *
 * afficher_file_grafhique(tab, tete);
 *
 * // Défiler
 * tete--;
 *
 * afficher_file_grafhique(tab, tete);*/
