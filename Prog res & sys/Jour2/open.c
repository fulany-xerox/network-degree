#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

extern char *optarg;
extern int optopt;
int main(int argc,char  *argv[]) {
    if(argc<2){
        printf("Erreur: nombre d'argument insuffisant\n");
        printf("Usage: %s nomFichier\n",argv[0]);
        return 0;
    }
//     Ouverture en lecture seule
    int fd;
    fd=open(argv[1],O_RDONLY);
    if(fd==-1){
        perror("Erreur d'ouverture en lecture seule");
    }
    else
        printf("ouverture en lecture seule avec succès\n");

//     ouverture en ecriture seule

    fd=open(argv[1],O_WRONLY);
    if(fd==-1){
        perror("Erreur d'ouverture en écriture seule");
    }
    else
        printf("ouverture en ecriture seule avec succès\n");

//     ouverture en lecture ecriture

    fd=open(argv[1],O_RDWR);
    if(fd==-1){
        perror("Erreur d'ouverture en lecture écriture");
    }
    else
        printf("ouverture en lecture écriture avec succès\n");

 return 0;
}
