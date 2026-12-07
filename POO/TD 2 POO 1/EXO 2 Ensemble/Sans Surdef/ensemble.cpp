#include "ensemble.h"


Ensemble::Ensemble(int N){
    cout<<"Appel du constructeur d'adresse= "<<this<<endl;
    max=N;
    card=0;
    element=new int[N];
}

Ensemble::~Ensemble(){
    cout<<"Appel du destructeur d'adresse= "<<this<<endl;
    if(element)
        delete element;
}

int Ensemble::cardinal() {
    return card;
}

bool Ensemble::contient(int c) const{
    int i=0;
    if(i<card && element[i]!=c)
        i++;
    if(i<card)
        return true;
    return false;
}

void Ensemble::ajouter(int e){

if(card==max)
    cout<<"Ensemble plein"<<endl;
else{
    if((*this).contient(e)!=-1)
    cout<<e<< "est dèja dans l'ensemble"<<endl;
    else{
    element[card]=e;
    card++;
        }
    }
}

void Ensemble::supprimer(int e){
    if((*this).contient(e)==-1)
        cout<<e<<"n'est pas dans l'ensemble"<<endl;
    else{
        int p=(*this).contient(e);
        for(int i=p;i<card-1;i++){
            element[i]=element[i+1];
            card--;
        }
    }
}

void Ensemble::afficher() const{
        if(card==0)
            cout<<"E={ }"<<endl;
        else{
            if(card==1)
                cout<<"E={ "<<element[0]<<" }"<<endl;
            else{
                cout<<"E={ ";
                for(int i=0;i<card-1;i++)
                    cout<<element[i]<<" , ";
                cout<<element[card-1];
                cout<<" }";
            }
        }
}











