#include "ensemble.h"
#include <iostream>
#include <string>

int main() {
    Ensemble_Etu ens1(10);

    cout << "Ajout d'étudiants avec la méthode ajout:" << endl;
    ens1.ajout("P32 001", "Ndiaye", "Fatou", "SJP", "le 5 Mai 2001", "Une étudiante brillante en droit.");
    ens1.ajout("P32 002", "Fall", "Mamadou", "LSH", "le 20 Juin 2000", "Étudiant passionné par l'histoire.");
    ens1.ajout("P32 003", "Sarr", "Khady", "CRAC", "le 11 Mars 2002", "Très impliquée dans les projets associatifs.");
    ens1.ajout("P35 004", "Gueye", "Ibrahima", "SAT", "le 30 Septembre 2003", "Excellent en mathématiques.");
    ens1.ajout("P32 005", "Ba", "Mame Diarra", "SJP", "le 8 Décembre 2001", "Spécialiste en droit constitutionnel.");
    ens1.afficher();

    cout << "Ajout d'un étudiant avec l'opérateur <<:" << endl;
    Etudiant e;
    e.code = "P32 006";
    e.nom = "Diop";
    e.prenom = "Abdou";
    e.ufr = "SJP";
    e.date_naiss = "le 15 Avril 2000";
    e.description = "Étudiant en droit des affaires.";

    ens1 << e;
    ens1.afficher();

    cout << "Position de l'étudiant avec code P32 003: " << (ens1 % "P32 003") << endl;
    cout << "Position de l'étudiant avec code P99 999: " << (ens1 % "P99 999") << endl << endl;

    ens1 >> "P32 003";
    cout << "Après suppression de l'étudiant avec code P32 003:" << endl;
    ens1.afficher();

    cout << "Nombre d'étudiants dans l'UFR SJP: " << ens1.somme("SJP") << endl;
    cout << "Nombre d'étudiants dans l'UFR LSH: " << ens1.somme("LSH") << endl;
    cout << "Nombre d'étudiants dans l'UFR CRAC: " << ens1.somme("CRAC") << endl;
    cout << "Nombre d'étudiants dans l'UFR SAT: " << ens1.somme("SAT") << endl << endl;

    Ensemble_Etu ens2(10);
    ens2.ajout("P33 006", "Faye", "Alioune", "CRAC", "le 15 Août 2000", "Très bon en communication.");
    ens2.ajout("P32 007", "Seck", "Bineta", "LSH", "le 21 Janvier 2002", "Aime la littérature française.");
    ens2.ajout("P34 008", "Kane", "Cheikh", "SAT", "le 1er Février 2003", "Futur ingénieur informatique.");
    ens2.ajout("P32 009", "Lo", "Astou", "CRAC", "le 17 Novembre 2002", "Très créative en design.");
    ens2.ajout("P31 010", "Diop", "Ousmane", "LSH", "le 25 Juillet 2001", "Passionné par la philosophie.");
    ens2.ajout("P32 005", "Ba", "Mame Diarra", "SJP", "le 8 Décembre 2001", "Spécialiste en droit constitutionnel.");
    ens2.afficher();

    Ensemble_Etu ens_union = ens1 + ens2;
    cout << "Union des deux ensembles:" << endl;
    ens_union.afficher();

    Ensemble_Etu ens_inter = ens1 * ens2;
    cout << "Intersection des deux ensembles:" << endl;
    ens_inter.afficher();

    Ensemble_Etu ens3(5);
    ens3 = ens1;
    cout << "Ensemble après affectation:" << endl;
    ens3.afficher();

    Ensemble_Etu ens_iter(5);
    ens_iter.ajout("P40 001", "Mbaye", "Aminata", "SJP", "le 3 Mars 2000", "Étudiante en droit.");
    ens_iter.ajout("P40 002", "Niang", "Moussa", "LSH", "le 7 Juin 2001", "Étudiant en lettres.");
    ens_iter.ajout("P40 003", "Diallo", "Aïda", "CRAC", "le 12 Septembre 2002", "Étudiante en communication.");

    ens_iter.init();
    while (ens_iter.existe()) {
        Etudiant etud = ens_iter.prochain();
        cout << "Code: " << etud.code << ", Nom: " << etud.nom << ", Prénom: " << etud.prenom << endl;
    }

    return 0;
}
