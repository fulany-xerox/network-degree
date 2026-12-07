#include "dictionnaire.hpp"

int main()
{
    Dictionnaire D1;
    char mot1[]="bonjour";
    char mot2[]="courir";
    char mot3[]="dormir";
    char mot4[]="masquer";
    char mot5[]="oppose";
    char mot6[]="quitter";

    char t_mot1[]="Hello";
    char t_mot2[]="run";
    char t_mot3[]="sleep";
    char t_mot4[]="hidden";
    char t_mot5[]="opposite";
    char t_mot6[]="leave";


    D1.ajouter(mot1,t_mot1);
    D1.ajouter(mot2,t_mot2);
    D1.ajouter(mot3,t_mot3);
    D1.ajouter(mot4,t_mot4);
    D1.ajouter(mot5,t_mot5);
    D1.ajouter(mot6,t_mot6);

    D1.affiche();

    int nbr_mot=D1.Get_nbr_paires();

    char *mot_chercher1=D1.DSearch(mot5,0,nbr_mot-1);
    if(mot_chercher1)
    {
        cout<<"\nLe mot oppose est dans le dictionnaire et se traduit par "<<mot_chercher1<<"\n";
    }
    //char *mot_chaercher2=D1.DSearch("rien",0,nbr_mot-1);

}
