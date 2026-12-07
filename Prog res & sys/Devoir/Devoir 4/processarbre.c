#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>

void creer_arbre(int niv_init, int profon_max){
    if(niv_init >= profon_max){
        return;
    }
    
    pid_t pidfils1 = fork();
    
    switch(pidfils1){
        case -1:
            perror("Erreur fork ");
            exit(1);
            
        case 0:
            printf("Niveau %d: Processus %d de parent %d et fils gauche\n", 
                   niv_init + 1, getpid(), getppid());
            creer_arbre(niv_init + 1, profon_max);
            exit(0);
            
        default:
            break;
    }
    
    pid_t pidfils2 = fork();
    
    switch(pidfils2){
        case -1:
            perror("Erreur fork");
            exit(1);
            
        case 0:
            printf("Niveau %d: Processus %d de parent %d et fils droit\n", 
                   niv_init + 1, getpid(), getppid());
            creer_arbre(niv_init + 1, profon_max);
            exit(0);
            
        default:
            break;
    }
    wait(NULL);
    wait(NULL);
}




int main( int argc, char *argv[] ){
    if( argc < 2 ){
        printf("nombre d'arguments est insuffisant , usage: %s K\n", argv[0]);
        return 1;
    }
    
    int K = atoi(argv[1]);
    
    if(K < 0){
        printf("K ne peut pas être négatif \n");
        return 1;
    }
    
    printf("arbre binaire de profondeur %d cree , la racine est %d\n\n", K,getpid());
    
    creer_arbre(0, K);
    
    return 0;
}

