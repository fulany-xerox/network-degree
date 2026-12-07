#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define taille 255

void archivage(int n, char *files[]) {
    int i, fd, taille, rd;
    char buff[1024];

    for(i = 0; i < n; i++) {

        // 1) Nom du fichier (en 255 chars)
        char name[taille] = {0};
        strncpy(name, files[i], taille-1);
        write(STDOUT_FILENO, name, taille);

        // 2) Taille
        fd = open(files[i], O_RDONLY);
        struct stat s;
        fstat(fd, &s);
        taille = s.st_taille;
        write(STDOUT_FILENO, &taille, sizeof(int));

        // 3) Données
        while((rd = read(fd, buff, sizeof(buff))) > 0)
            write(STDOUT_FILENO, buff, rd);

        close(fd);
    }
}

void extraction(char *archive) {
    int fd = open(archive, O_RDONLY);
    char name[taille];
    int taille, rd;
    char buff[1024];

    while(read(fd, name, taille) == taille) {

        // Lire taille du fichier
        read(fd, &taille, sizeof(int));

        // Créer fichier de sortie
        int out = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        // Copier les données
        while(taille > 0) {
            int c =
            if (taille > sizeof(buff)) 
            	return sizeof(buff);
            else 
            	return taille;
            rd = read(fd, buff, c);
            write(out, buff, rd);
            taille -= rd;
        }

        close(out);
    }

    close(fd);
}

int main(int argc, char *argv[]) {

    if(argc >= 3 && strcmp(argv[1], "-e") == 0) {
        extraction(argv[2]); // ./arch -e archive
    } else {
        archivage(argc-1, &argv[1]); // ./arch f1 f2 f3 > archive
    }

    return 0;
}

