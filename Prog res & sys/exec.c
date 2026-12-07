#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv){
    // printf("Nous sommes sur le programme\n");
     //execlp("ls", "ls", "-a", "-l","-h",(char *)0);
     //perror("Code non execute\n");

    char *argvExe[]= {"ls", "ls", "-a", "-l","-h",(char *)0};
    execvp(argv[0], argv);
    perror("Code non execute\n");
    return 0;
}
