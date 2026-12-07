#ifndef SOCIETE_H
#define SOCIETE_H
#include <iostream>
#include <iomanip>
using namespace std;

struct Voiture{
    char clé[50];
    char marque[50];
    char gamme[50];
    int année;
    char modele[50];
    char presentation[100];
};


class Societe{
private:
    int nbml;
    int nbmc;
    Voiture ***V; //un tableau de lignes, où chaque ligne est un tableau de pointeurs vers des voitures.
public:
    Societe(int,int);
    ~Societe();
    Societe(const Societe&);
    void insertion(Voiture);
    void supprimer(char*);
    bool rechercher(char*);
    int h(char*);
    void afficher() const;
};

#endif
