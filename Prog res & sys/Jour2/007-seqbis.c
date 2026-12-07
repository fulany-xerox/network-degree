#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
extern char *optarg;
extern int optopt;

int main(int argc,char  *argv[]) {

    // deux options
    // -p entier pour pas
//  -n entier pour la borne max


    int opt;
    int pas=1;
    int nmax=0;
    while((opt=getopt(argc,argv,":n:p:"))!=-1){
        switch(opt){
            case 'n':
               nmax=atoi(optarg);
               break;
            case 'p':
                pas=atoi(optarg);
                break;
            case ':':
                printf("Erreur : argument absent pour l'option -%c \n",optopt);
                return 0;
            case '?':
               printf("Erreur : option -%c inconnue \n",optopt);
                return 0;
        }
    }
    for(int i=1; i<=nmax;i=i+pas){
        printf("%d\n",i);
    }

    return 0;
}
