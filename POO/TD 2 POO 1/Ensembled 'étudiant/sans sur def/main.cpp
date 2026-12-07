#include "ensemble.h"

int main(){
    Ensemble_Etu Ens_Etu1(20);
    Ens_Etu1.ajout("P32 001", "Ndiaye", "Fatou", "SJP", "le 5 Mai 2001", "Une étudiante brillante en droit.");
    Ens_Etu1.ajout("P32 002", "Fall", "Mamadou", "LSH", "le 20 Juin 2000", "Étudiant passionné par l'histoire.");
    Ens_Etu1.ajout("P32 003", "Sarr", "Khady", "CRAC", "le 11 Mars 2002", "Très impliquée dans les projets associatifs.");
    Ens_Etu1.ajout("P35 004", "Gueye", "Ibrahima", "SAT", "le 30 Septembre 2003", "Excellent en mathématiques.");
    Ens_Etu1.ajout("P32 005", "Ba", "Mame Diarra", "SJP", "le 8 Décembre 2001", "Spécialiste en droit constitutionnel.");

    Ens_Etu1.afficher();
    Ens_Etu1.suprimer("P32 003");

    Ensemble_Etu Ens_Etu3=Ens_Etu1;

    Ens_Etu3.suprimer("P32 005");

    Ens_Etu3.afficher();

    Ensemble_Etu Ens_Etu2(10);
    Ens_Etu2.ajout("P33 006", "Faye", "Alioune", "CRAC", "le 15 Août 2000", "Très bon en communication.");
    Ens_Etu2.ajout("P32 007", "Seck", "Bineta", "LSH", "le 21 Janvier 2002", "Aime la littérature française.");
    Ens_Etu2.ajout("P34 008", "Kane", "Cheikh", "SAT", "le 1er Février 2003", "Futur ingénieur informatique.");
    Ens_Etu2.ajout("P32 009", "Lo", "Astou", "CRAC", "le 17 Novembre 2002", "Très créative en design.");
    Ens_Etu2.ajout("P31 010", "Diop", "Ousmane", "LSH", "le 25 Juillet 2001", "Passionné par la philosophie.");

    Ens_Etu2.afficher();
    Ens_Etu2.suprimer("P34 008");
    Ensemble_Etu Ens_Etu4(10);
    Ens_Etu4=Ens_Etu2;
    Ens_Etu4.afficher();

    return 0;
}
