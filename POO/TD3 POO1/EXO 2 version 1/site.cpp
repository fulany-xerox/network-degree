#include "site.h"
#include <iostream>
#include <cstring>

site::site()
{
    liste = nullptr;
    // cout<<"Appel du constructeur de site"<<endl;
}

site::site(site& other)
{
    // On copie les documents (à améliorer si on connaît la taille)
    liste = new document(*other.liste);
    // cout<<"Appel du constructeur de recopie site"<<endl;
}

site::~site()
{
    if (liste)
        delete liste;
    // cout<<"Appel du destructeur de site"<<endl;
}

void site::ajouter(document d)
{
    // Très simple : remplace l’ancien par le nouveau (à améliorer avec tableau dynamique)
    if (liste)
        delete liste;
    liste = new document(d);
}

void site::supprimer(document d)
{
    if (liste)
    {
        delete liste;
        liste = nullptr;
    }
}

bool site::rechercher(char* m_cle)
{
    if (!liste)
        return false;

    return liste->contientMotCle(m_cle);
}
