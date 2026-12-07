#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

int main(int argc,char  *argv[]) {
    if(argc<3){
        printf("Erreur: nombre d'arguments insufisant\n");
        printf("Usage: %s nomFichier\n", argv[0]);
        return 0;
    }
//     recuperer l'entier n
    int n=atoi(argv[1]);

//     creer le fichier filename
    int fd=open (argv[2], O_CREAT | O_EXCL | O_WRONLY, S_IRUSR | S_IWUSR|
    S_IRGRP | S_IROTH);
    if(fd==-1){
        perror("Erreur de creation du fichier\n");
        return 0;
    }
    int i;
    int resultat;
    char buff[10]={0};
    for(i=0;i<n ;i++){
        sprintf(buff,"%d\n",i);
     resultat=write(fd,buff,strlen(buff));
     if(resultat==-1){
         perror("Erreur d'écriture dans le fichier\n");
         return 0;
        }
    }

    close(fd);
return 0;
}
