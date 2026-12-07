#include <iostream>
#include "site.h"
#include "document.h"

int main()
{
    // Création d'un document
    document doc1((char*)"Document1");
    document doc2((char*)"Document 2");
    document doc3((char*)"Document 3");
    document doc4((char*)"Document 4");

    // On suppose qu'on a une méthode pour ajouter un mot-clé à un index
    cout<<"Document 1"<<endl;
    doc1.ajouterMotCle(0, (char*)"culture");
    doc1.ajouterMotCle(1, (char*)"histoire");
    doc1.afficher();

    cout<<"Document 2"<<endl;
    doc2.ajouterMotCle(0, (char*)"Art");
    doc2.ajouterMotCle(1, (char*)"Geographie");
    doc2.afficher();

    cout<<"Document 3"<<endl;
    doc3.ajouterMotCle(0, (char*)"Info");
    doc3.ajouterMotCle(1, (char*)"Cyber");
    doc3.afficher();

    // Création d'un site
    site monSite;

    // Ajout du document au site
    monSite.ajouter(doc1);

    // Recherche d'un mot-clé
    if (monSite.rechercher((char*)"histoire"))
        std::cout << "Mot-clé trouvé dans le document !" << std::endl;
    else
        std::cout << "Mot-clé non trouvé." << std::endl;

    // Suppression du document
    monSite.supprimer(doc1);

    // Vérification après suppression
    if (!monSite.rechercher((char*)"culture"))
        std::cout << "Le document a bien été supprimé." << std::endl;
    cout<<endl;
    cout<<"Invocation du constructeur de copie"<<endl;
    document doc5=doc2;
    doc5.afficher();

    cout<<"Operateur d'affectation d4=d3"<<endl;
    doc4=doc3;
    doc4.afficher();
    return 0;
}
