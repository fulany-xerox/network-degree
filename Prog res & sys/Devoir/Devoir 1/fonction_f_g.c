#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <math.h>

double f(int n) {
    return pow(2, n);
}

double g(int m) {
    return 2 * m;
}

int main(int argc, char *argv[]) {
    if (argc == 3 || argc == 4) {
        int opt;
        int dernier = 0; // 1 si dernière option = -f, 2 si dernière = -g
        int f_exist = 0, g_exist = 0;
        int argument = atoi(argv[2]); // on suppose que l'entier est toujours argv[2]

        while ((opt = getopt(argc, argv, "fg")) != -1) {
            switch (opt) {
                case 'f':
                    f_exist = 1;
                    dernier = 1;
                    break;
                case 'g':
                    g_exist = 1;
                    dernier = 2;
                    break;
                case '?':
                    printf("ERREUR: option -%c inconnue\n", optopt);
                    exit(-1);
            }
        }

        if (argc == 3) {
            if (f_exist)
                printf("f(%d) = %.2lf\n", argument, f(argument));
            else if (g_exist)
                printf("g(%d) = %.2lf\n", argument, g(argument));
        }
        else {
            if (f_exist && g_exist) {
                if (dernier == 1)
                    printf("fog(%d) = %.2lf\n", argument, f(g(argument)));
                else
                    printf("gof(%d) = %.2lf\n", argument, g(f(argument)));
            }
        }
    } else {
        printf("ERREUR: nombre d'arguments insuffisant\n");
        printf("Usage : %s -f entier        => f(n)\n", argv[0]);
        printf("        %s -g entier        => g(n)\n", argv[0]);
        printf("        %s -f entier -g     => gof(n)\n", argv[0]);
        printf("        %s -g entier -f     => fog(n)\n", argv[0]);
    }
    return 0;
}
