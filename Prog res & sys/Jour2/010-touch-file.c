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
        printf("Usage: %s nomFichierAcreer\n",argv[0]);
        return 0;
    }
// cretion du fichier avec des droits 775
    int fd;
    fd=open(argv[1],O_WRONLY | O_CREAT | O_EXCL,
            S_IRUSR | S_IWUSR|
            S_IRGRP | S_IWGRP|
            S_IROTH);

    if(fd==-1){
        perror("Erreur de création du fichier :");
        return 0;
    }
    else
        printf("Creation de %s avec succès\n",argv[1]);


    return 0;
}
