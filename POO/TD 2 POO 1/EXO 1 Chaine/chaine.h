#ifndef CHAINE_H_INCLUDED
#define CHAINE_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <cstdio>

using namespace std;

class str{
private:
    unsigned int longueur;
    char* c;
public:
    str();
    str(char*);
    str(str&);
    ~str();
    str& operator=(const str&);//l'opérateur d'affectation se fait toujours par réference
    bool operator==(const str&);
    str operator+(const str&);
    char& operator[](int); //char&
    void afficher() const;


    // friend ostream& operator<<(ostream&, const str& );
};


#endif
