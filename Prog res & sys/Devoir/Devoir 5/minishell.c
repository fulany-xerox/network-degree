#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

void execute(char* argv[]){
    int pidfils;
    pidfils = fork();
    switch(pidfils){
        case -1:
            perror("Erreur de creation du processus");
            break;
        case 0:
            execvp(argv[0], argv);
            perror("Erreur execution");
            exit(1);
            break;
        default:
            wait(NULL);
    }
}

int main(int argc, char* argv[]){
    char cmd[255];
    int i;
    char* argvExec[255];
    char* listecmd[255];
    int nbrcmds;
    
    do{
        printf("Minishell > ");
        fgets(cmd, 255, stdin);
        
        
        cmd[strcspn(cmd, "\n")] = '\0';
        
        if(strlen(cmd) == 0)
            continue;
        
        nbrcmds = 0;
        listecmd[nbrcmds] = strtok(cmd, ";");
        while(listecmd[nbrcmds] != NULL){
            nbrcmds++;
            listecmd[nbrcmds] = strtok(NULL, ";");
        }
        
        for(int c = 0; c < nbrcmds; c++){
            char* cmd = listecmd[c];
            i = 0;
            
            while(*cmd == ' ')
                cmd++;
            
            if(strlen(cmd) == 0)
                continue;
            
            for(int j = 0; j < 255; j++)
                argvExec[j] = NULL;
            
            argvExec[i] = strtok(cmd, " ");
            while(argvExec[i] != NULL){
                i++;
                argvExec[i] = strtok(NULL, " ");
            }
            
            if(argvExec[0] != NULL){
                execute(argvExec);
            }
        }
        
    }while(strcmp(cmd, "quit") != 0);

    return 0;
}