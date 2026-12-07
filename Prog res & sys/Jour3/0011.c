#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

int main(int argc,char  *argv[]) {
    if(argc<2){
        printf("Erreur: nombre d'arguments insufisant\n");
        printf("Usage: %s nomFichier\n", argv[0]);
        return 0;
    }
//     ouvrir e fichier en lecture
    int fd=open(argv[1],O_RDONLY );
    if(fd==-1){
        perror("Erreur d'ouverture du fichier :");
        return 0;
    }

//     Affiche son contenu
    char c ;
    while(read(fd,&c, sizeof(char)) > 0){
        printf("%c",c);
    }
    close(fd);
    return 0;
}
