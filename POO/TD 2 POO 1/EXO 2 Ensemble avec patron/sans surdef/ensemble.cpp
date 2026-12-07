#include"ensemble.h"

using namespace std;

template<class T>
ensemble<T>::ensemble()
{
    taille=0;
    contenue=new T[NMAX];
    cout<<"appel du constructeura l'adr="<<this<<endl;
}
template<class T>
ensemble<T>::~ensemble()
{
    if(contenue)
        delete contenue;
    cout<<"appel du destructeur a l'adr="<<this<<endl;
}
template <class T>
ensemble<T>::ensemble(const ensemble& e)
{
    taille=0;
    contenue=new T[NMAX];
    for(int i=0;i<e.taille;i++)
        contenue[i]=e.contenue[i];
    cout<<"appel du constructeur de recopie a l'adr="<<this<<endl;
}

template<class T>
int ensemble<T>::cardinal()const{
    return taille;

}


template<class T>
int ensemble<T>::contient(T n)const
{
    int i=0;
    while(i<taille && contenue[i]!=n)
        i++;
    if (i>=taille)
        return -1;
    return i;
}

template<class T>
void ensemble<T>::ajouter(T e)
{
    if(taille<NMAX)
    {
        contenue[taille]=e;
        taille++;
    }
    else
        cout<<"ensemble plein"<<endl;
}
template<class T>
void ensemble<T>::supprimer(T e)
{
    int n=contient(e);
    if(n==-1)
        cout<<"element non present"<<endl;
    else
    {
        for(int i=n;i<NMAX;i++)
            contenue[i]=contenue[i+1];
        taille--;
    }
}
template<class T>
void ensemble<T>::afficher()const
{
    if(taille!=0)
        for(int i=0;i<taille;i++)
            cout<<contenue[i]<<"|";
    cout<<"vide ∅"<<endl;
}











