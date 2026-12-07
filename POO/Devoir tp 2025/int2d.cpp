#include "int2d.h"


int2d::int2d(int l,int c){
    nlig=l;
    ncol=c;
    adr=new int[nlig*ncol];
    cout<<"Appel du constructeur d'adresse="<<this<<endl;
}


int2d::~int2d(){
    delete adr;
    cout<<"Appel du destructeur d'adresse="<<this<<endl;
}


int& int2d::operator()(int i , int j){

    return adr[ i*ncol + j];

}
