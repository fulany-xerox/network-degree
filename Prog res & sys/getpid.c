#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main (int argc , char const *argv[]){


printf("Le Process ID est %d\n”, (int) getpid ();
printf("Le process ID du parent est %d\n”, (int) getppid ());



return 0;
}


