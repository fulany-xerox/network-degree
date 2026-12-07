#include "document.h"

 document::document(char* t)
 {
     titre=new char[strlen(t)+1];
     strcpy(titre,t);
     for(int i=0; i<10; i++)
         mot_cle[i]=NULL;
     // cout<<"Appel du constructeur de document"<<endl;
 }

 document::~document()
 {
     // Libération des mots-clés
     for (int i = 0; i < 10; ++i)
     {
         if (mot_cle[i] != nullptr)
         {
             delete[] mot_cle[i];  // delete[] car new[]
             mot_cle[i] = nullptr;
         }
     }

     // Libération du titre
     if (titre != nullptr)
     {
         delete[] titre;  // delete[] car new[]
         titre = nullptr;
     }
     // cout<<"Appel du destructeur de document"<<endl;
 }



 void document::ajouterMotCle(int index, char* mot)
 {
     if (index >= 0 && index < 10)
     {
         if (mot_cle[index])
             delete[] mot_cle[index];

         mot_cle[index] = new char[strlen(mot) + 1];
         strcpy(mot_cle[index], mot);
     }
 }



 bool document::contientMotCle(char* mot) const
 {
     for (int i = 0; i < 10; ++i)
     {
         if (mot_cle[i] != nullptr && strcmp(mot_cle[i], mot) == 0)
         {
             return true;
         }
     }
     return false;
 }

 document::document(const document& d)
 {
     titre = new char[strlen(d.titre) + 1];
     strcpy(titre, d.titre);

     for (int i = 0; i < 10; ++i)
     {
         if (d.mot_cle[i])
         {
             mot_cle[i] = new char[strlen(d.mot_cle[i]) + 1];
             strcpy(mot_cle[i], d.mot_cle[i]);
         }
         else
         {
             mot_cle[i] = nullptr;
         }
     }
     // cout<<"Appel du constructeur de recopie de document"<<endl;
 }

 document& document::operator=(const document& d)
 {
     if (this != &d)
     {
         // Libération des anciens mots clés
         for (int i = 0; i < 10; ++i)
         {
             if (mot_cle[i])
             {
                 delete[] mot_cle[i];
                 mot_cle[i] = nullptr;
             }
         }

         // Libération de l'ancien titre
         if (titre)
         {
             delete[] titre;
             titre = nullptr;
         }

         // Copie du titre
         titre = new char[strlen(d.titre) + 1];
         strcpy(titre, d.titre);

         // Copie des mots-clés
         for (int i = 0; i < 10; ++i)
         {
             if (d.mot_cle[i])
             {
                 mot_cle[i] = new char[strlen(d.mot_cle[i]) + 1];
                 strcpy(mot_cle[i], d.mot_cle[i]);
             }
             else
             {
                 mot_cle[i] = nullptr;
             }
         }
     }

     return *this;
 }



 void document::afficher() const
 {
     cout << "Titre : " << (titre ? titre : "Aucun") << endl;
     cout << "Mots-clés : ";

     bool vide = true;
     for (int i = 0; i < 10; ++i)
     {
         if (mot_cle[i] != nullptr)
         {
             cout << mot_cle[i] << " ";
             vide = false;
         }
     }

     if (vide)
         cout << "Aucun";

     cout << endl;
 }


