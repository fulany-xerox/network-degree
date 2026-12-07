#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(int argc, char **argv){
int pidFils;

    for(int i = 0; i<10; i++){
        pidFils = fork();
        switch(pidFils){
            case -1:
                perror("Erreur");
                break;
            case 0:
                printf("%d -> %d;\n", getppid(), getpid());
                //return 0;
                break;
            default:
            wait(NULL);
            return 0;
        }
    }
        
    return 0;
}
