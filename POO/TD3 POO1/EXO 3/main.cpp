#include "salarier.h"
#include "admin.h"
#include "prof.h"
#include <iostream>
using namespace std;

int main()
{
    cout<<"========POUR LES SALARIER============="<<endl;

    salarie S("NDIAYE", "Modou"),S0("DIOP","Cheikh");
    S.afficher();
    salarie S1=S;
    S1=S0;
    cout<<"Après affectation de S1 à S0 :"<<endl;
    S1.afficher();

    cout<<"========== POUR LES PROF========="<<endl;

     professeur P("FALL", "Aliou", "DEUG");
     professeur P1("Diop", "Fatou", "DEUG");
     P.ajout_matiere("Maths");
     P.ajout_matiere("Physique");
     P.ajout_matiere("Chimie");
     P1.ajout_matiere("Algo3");
     P1.ajout_matiere("POO");
     professeur P3=P;
     administratif A("FALL", "Amadou", "Directeur");
     administratif A1("LY", "Samba", "Dradjoint");
     administratif A3=A;
     cout<<endl;
     P.afficher(); cout<<"\n============================="<<endl;
     P3.afficher(); cout<<"\n============================="<<endl;
     A3.afficher(); cout<<"\n============================="<<endl;
     A=A1;
     cout<<"apres affectation de A1 dans A :"<<endl;
     A.afficher();
     P1=P;
     cout<<"apres affectation de P dans P1 :"<<endl;
     P1.afficher();

     cout<<"affectation de la classe dérivée à la classe de base\n"<<endl;
     S=A;
     S.afficher();


    return 0;
}
/*
salarie S("DIAO" , "Fatou") ,*adr;
professeur  P("Diouf" , "Mamadou" , "maaster");
administratif A("DIA" , "Abou" , "secretaire");
int choix;
cout<<"salarie(1) ou professeur(2) ou administratif(3)";
cin>>choix;
switch (choix)
{
    case 1: adr=&S ;
    break;

    case 2: adr=&P ;
    break;
    case 3: adr=&A ;
    break;

    default: adr=NULL;
}
if (adr)
{
    adr->afficher();
}



















//professeur p=P;
//cout<<" Nom (professeur)    : "<<p.get_nom()<<endl;

/*cout<<" Nom (salarie)    : "<<S.get_nom()<<endl;
 cout<<" Prenom (salarie*) : "<<S.get_prenom()<<endl;
 cout<<" Diplome (prof)   : "<<P.get_diplome()<<endl;
 cout<<"\n Matiere[0] : "<<P.get_matiere(0);
 cout<<"\n Matiere[1] : "<<P.get_matiere(1);*/

/*P.afficher();
 S.afficher();          *
 A.afficher();*/

/*
 salarie *s;             *
 int rep;
 cout << "\n Salarie (0) ou professeur (1) ou administratif (2) : ";
 cin >> rep;
 switch(rep)
 {
     case 0 : s = &S; break;
     case 1 : s = &P; break;
     case 2 : s = &A; break;
     default : s = NULL;
     }
     if (s) s->afficher();*/
