#include <stdio.h>
#include <unistd.h>
extern char *optarg;
extern int optopt;
int main(int argc,char  *argv[]) {

    //     déclarer un entier pour recevoir le code ascii de l'option
    int opt;


    while((opt=getopt(argc,argv, "lm:nk"))!=-1){
        switch(opt){
            case 'l':
            case 'n':
            case 'k':
                printf("Présence de l'option -%c \n",opt);
                break;
            case 'm':
                printf("Option -%c: argument: %s \n",opt, optarg);
                break;
            case ':':
                printf("option -%c necesite un argument\n",optopt);
                break;
            case '?':
                printf("Option -%c inconnue \n",optopt);
                break;
        }
    }

    return 0;
}
