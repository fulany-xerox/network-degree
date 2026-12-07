#ifndef CERCLE_H_INCLUDED
#define CERCLE_H_INCLUDED
#include <iostream>
#include <iomanip>
#include <math.h>

using namespace std;
const int pi=3.14;

struct centre{
   unsigned int a;
   unsigned int b;
};


class cercle{

private:
    unsigned int rayon;
    centre c;

public:
    cercle(unsigned int=0,unsigned int=0,unsigned int=0);
    ~cercle();
    unsigned int GetRayon() const;
    centre  GetCentre() const;
    unsigned int perimetre() const;
    float surface() const;
    void setRayon(unsigned int);
    void setCentre(centre) ;
    bool compare(const cercle&) const;
    void afficher_cercle() const;
};

void afficher_centre(centre);
void dessiner_cercle(cercle&);

#endif
