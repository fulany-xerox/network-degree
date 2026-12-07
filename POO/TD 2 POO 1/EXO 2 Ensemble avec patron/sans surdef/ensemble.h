#include<iostream>
#define NMAX 100

template<class T>
class ensemble
{
private:
    int taille;
    T* contenue;
public:
    ensemble();
    ~ensemble();
    ensemble(const ensemble& e);
    int cardinal()const;
    void ajouter(T e);
    void supprimer(T e);
    int contient(T n)const;
    void afficher()const;
    /*
     * ensemble& operator<<(const ensemble& e);
     * ensemble& operator>>(const ensemble& e);
     * bool operator%(int )const;
     */
};
