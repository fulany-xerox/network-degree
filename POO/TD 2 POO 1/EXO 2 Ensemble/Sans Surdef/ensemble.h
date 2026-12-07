#ifndef ENSEMBLE_H_INCLUDED
#define ENSEMBLE_H_INCLUDED
#include <iostream>
using namespace std;
class Ensemble{
private:
    int max;
    int card;
    int *element;
public:
    Ensemble(int);
    ~Ensemble();
    int cardinal();
    void ajouter(int);
    void supprimer(int);
    bool contient(int) const;
    void afficher() const;
};


#endif
