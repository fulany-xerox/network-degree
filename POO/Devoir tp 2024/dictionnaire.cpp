#include "dictionnaire.hpp"

Dictionnaire::Dictionnaire()
{
    traductions=new traduction*[Nmax];
    if(!traductions)
    {
        exit(-1);
    }
    nbr_paires=0;
}

Dictionnaire::~Dictionnaire()
{
    if(traductions)
    {
        for(int i=0;i<nbr_paires;i++)
        {
            if(traductions[i])
            {
                if(traductions[i]->mot1) delete traductions[i]->mot1;
                if(traductions[i]->mot2) delete traductions[i]->mot2;
            }
            delete traductions[i];
        }
        delete traductions;
    }
}

void Dictionnaire::ajouter(char* mot1,char* mot2)
{
    if(nbr_paires<Nmax)
    {
        traductions[nbr_paires]=new traduction;
        if(!traductions[nbr_paires])
            exit(-1);

        traductions[nbr_paires]->mot1=new char[strlen(mot1)+1];
        if(!traductions[nbr_paires]->mot1)
            exit(-1);
        strcpy(traductions[nbr_paires]->mot1,mot1);

        traductions[nbr_paires]->mot2=new char[strlen(mot2)+1];
        if(!traductions[nbr_paires]->mot2)
            exit(-1);
        strcpy(traductions[nbr_paires]->mot2,mot2);

        nbr_paires++;
    }
}

Dictionnaire::Dictionnaire(Dictionnaire& D2)
{
    traductions=new traduction*[Nmax];
    if(!traductions)
    {
        exit(-1);
    }
    nbr_paires=0;

    for(int i=0;i<D2.nbr_paires;i++)
    {
        traductions[i]=new traduction;
        if(!traductions[i])
            exit(-1);

        traductions[i]->mot1=new char[strlen(D2.traductions[i]->mot1)+1];
        if(!traductions[i]->mot1)
            exit(-1);

        traductions[i]->mot2=new char[strlen(D2.traductions[i]->mot2)+1];
        if(!traductions[i]->mot2)
            exit(-1);

        nbr_paires++;
    }
}

Dictionnaire& Dictionnaire::operator=(Dictionnaire& D2)
{
    if(this==&D2) return *this;

    if(traductions)
    {
        for(int i=0;i<nbr_paires;i++)
        {
            if(traductions[i])
            {
                if(traductions[i]->mot1) delete traductions[i]->mot1;
                if(traductions[i]->mot2) delete traductions[i]->mot2;
            }
            delete traductions[i];
        }
        delete traductions;
    }

    traductions=new traduction*[Nmax];
    if(!traductions)
    {
        exit(-1);
    }
    nbr_paires=0;

    for(int i=0;i<D2.nbr_paires;i++)
    {
        traductions[i]=new traduction;
        if(!traductions[i])
            exit(-1);

        traductions[i]->mot1=new char[strlen(D2.traductions[i]->mot1)+1];
        if(!traductions[i]->mot1)
            exit(-1);

        traductions[i]->mot2=new char[strlen(D2.traductions[i]->mot2)+1];
        if(!traductions[i]->mot2)
            exit(-1);

        nbr_paires++;
    }

    return *this;
}

char* Dictionnaire::DSearch(char* mot1,int debut,int fin)
{
    while(debut<fin)
    {
        int milieu=(debut-fin)/2;
        if(strcmp(traductions[milieu]->mot1,mot1)==0)
        {return traductions[milieu]->mot2;}
        if(strcmp(traductions[milieu]->mot1,mot1)>0)
        {return (*this).DSearch(mot1,debut,milieu-1);}

        return (*this).DSearch(mot1,milieu+1,fin);
    }
    return NULL;
}

void Dictionnaire::affiche()
{
    if(traductions)
    {
        cout <<"Francais                   Anglais\n";
        for(int i=0;i<nbr_paires;i++)
        {
            cout<< traductions[i]->mot1 <<" <=> " << traductions[i]->mot1 <<"\n";
        }
    }
}
int Dictionnaire::Get_nbr_paires()
{
    return nbr_paires;
}

