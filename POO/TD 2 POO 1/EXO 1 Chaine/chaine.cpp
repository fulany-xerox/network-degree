#include "chaine.h"

str::str() {
    cout<<"Appel du constructeur d'adresse= " <<this<<endl;
    longueur=0;
    c=NULL;
}


str::str(char* ch){
    unsigned int l=0, i=0;
    while ch[l]!='\0'
        l++;
    cha=new char[l]
    while ch[i]!='\0'{
        cha[i]=ch[i];
        i++;
    }

}

str::str(str& s){
    cout<<"Appel du constructeur de copie d'adress= " <<this<<endl;
    longueur=s.longueur
    ch=new char[longueur]
    int i=0;
    while (ch[i]!='\0'){
        ch[i]=s.ch[i];
        i++;
    }
}


str::~str(){
    cout<<"Appel du destructeur d'adresse= " <<this<<endl;
    if(c) delete ch;
}


str::str operator=(const str& egal){
    if(this==&egal)
        return *this
        delete this->c;
    this->longueur=egal.longueur;
    ch=new char[longueur+1]
    int i=0
    while (egal.ch[i]!='\0'){
        ch[i]=ega.chl[i];
        i++;
    }
    return (*this);
}

bool::str operator==(const str& comp){

}

