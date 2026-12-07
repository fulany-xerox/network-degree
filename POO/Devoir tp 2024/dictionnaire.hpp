#ifndef DICTIONNAIRE_HPP_INCLUDED
#define DICTIONNAIRE_HPP_INCLUDED


#include <iostream>
#include <cstring>
using namespace std;


#define Nmax 100

struct traduction
{
    char* mot1;
    char* mot2;
};

class Dictionnaire
{
private:
    traduction **traductions;
    int nbr_paires;
public:
    Dictionnaire();
    ~Dictionnaire();
    void ajouter(char*, char*);
    char* DSearch(char*, int, int);

    Dictionnaire(Dictionnaire&);
    Dictionnaire& operator=(Dictionnaire&);

    void affiche();
    int Get_nbr_paires();
};

#endif
