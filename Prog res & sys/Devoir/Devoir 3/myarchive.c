#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define NMAX 256

typedef struct {
    char nom[NMAX];
    mode_t permissions;
    off_t taille;
} metadonne;


void creer_archive(char *nom_archive, char **fichiers, int nbr_fichiers);
void extraire_archive(char *nom_archive);
void afficher(char *nom_programme);



int main(int argc, char *argv[]) {
    if(argc < 2) {
        afficher(argv[0]);
        exit(1);
    }
    

    if(strcmp(argv[1], "-e") == 0) {
        if(argc != 3) {
            printf("Erreur du nom de l'archive à extraire\n");
            afficher(argv[0]);
            exit(1);
        }
        extraire_archive(argv[2]);
    }
    
    else {
        if(argc < 3) {
            printf("Erreur nbr de fichier à archiver est insuffisant\n");
            afficher(argv[0]);
            exit(1);
        }
        char *nom_archive = argv[1];
        char **fichiers = &argv[2];
        int nbr_fichiers = argc - 2;
        
        creer_archive(nom_archive, fichiers, nbr_fichiers);
    }
    
    return 0;
}



void afficher(char *nom_programme) {
    printf("Usage:\n");
    printf("  Création : %s archive.l3info fichier1 fichier2 [...]\n", nom_programme);
    printf("  Extraction : %s -e archive.l3info\n", nom_programme);
}

void creer_archive(char *nom_archive, char **fichiers, int nbr_fichiers) {
    int fd_archive, fd_fichier;
    metadonne *metadone;
    struct stat st;
    char buf[500];
    int nb_lu, nb_ecrit;
    
    

    fd_archive = open(nom_archive, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd_archive == -1) {
        perror("Erreur création archive");
        exit(-1);
    }
    
    printf("Création de l'archive '%s' avec %d fichier(s)...\n", nom_archive, nbr_fichiers);
    

    metadone = (metadonne *)malloc(nbr_fichiers * sizeof(metadonne));
    if(!metadone) {
        perror("Erreur allocation mémoire");
        close(fd_archive);
        exit(-1);
    }
    
    
    for(int i = 0; i < nbr_fichiers; i++) {
        if(stat(fichiers[i], &st) == -1) {
            perror("Erreur acces fichier");
            free(metadone);
            close(fd_archive);
            exit(-1);
        }
        memset(metadone[i].nom,0, NMAX);
        strncpy(metadone[i].nom, fichiers[i], NMAX - 1);
        metadone[i].nom[NMAX - 1] = '\0';
        metadone[i].permissions = st.st_mode;
        metadone[i].taille = st.st_size;
        
        printf("  + %s (%lld octets)\n", metadone[i].nom, (long long)metadone[i].taille);
    }
    
    
    write(fd_archive, &nbr_fichiers, sizeof(int)); // ecrire le nbr de fichiers de 4 octets
    
    // ecrire le tableau metadonnee
    write(fd_archive, metadone, nbr_fichiers * sizeof(metadonne));
    
    for(int i = 0; i < nbr_fichiers; i++) {
        fd_fichier = open(fichiers[i], O_RDONLY);
        if(fd_fichier == -1) {
            printf("Ouverture impossible '%s'\n", fichiers[i]);
            continue;
        }
        
        while((nb_lu = read(fd_fichier, buf, sizeof(buf))) > 0) {
            nb_ecrit = write(fd_archive, buf, nb_lu);
            if(nb_ecrit != nb_lu) {
                perror("Erreur ecriture dans archive");
                break;
            }
        }
        
        close(fd_fichier);
    }
    
    free(metadone);
    close(fd_archive);
    
    printf("Archive cree avec succes!\n");
}

void extraire_archive(char *nom_archive) {
    int fd_archive, fd_fichier;
    int nbr_fichiers;
    metadonne *metadone;
    char buf[500];
    int nb_lu, nb_ecrit;
    off_t total_ecrit;
    
    // ouvrir l'archive en lecture
    fd_archive = open(nom_archive, O_RDONLY);
    if(fd_archive == -1) {
        perror("Erreur ouverture archive");
        exit(-1);
    }
    
    if(read(fd_archive, &nbr_fichiers, sizeof(int)) != sizeof(int)) {
        printf("archive corrompue\n");
        close(fd_archive);
        exit(1);
    }
    
    printf("Extraction de l'archive '%s' (%d fichier(s))...\n", nom_archive, nbr_fichiers);
    

    metadone = (metadonne *)malloc(nbr_fichiers * sizeof(metadonne));
    if(!metadone) {
        perror("Erreur allocation mémoire");
        close(fd_archive);
        exit(-1);
    }
    
    if(read(fd_archive, metadone, nbr_fichiers * sizeof(metadonne)) != nbr_fichiers * sizeof(metadonne)) {
        printf("Erreur: archive corrompue\n");
        free(metadone);
        close(fd_archive);
        exit(1);
    }
    
    // Extraire chaque fichier
    for(int i = 0; i < nbr_fichiers; i++) {
        printf("  Extraction: %s (%lld octets)...\n", metadone[i].nom, (long long)metadone[i].taille);
        
        // creer le fichier
        fd_fichier = open(metadone[i].nom, O_WRONLY | O_CREAT | O_TRUNC, 
                          metadone[i].permissions);
        if(fd_fichier == -1) {
            perror("Erreur creation fichier");
            continue;
        }
        
        total_ecrit = 0;
        while(total_ecrit < metadone[i].taille) {
            off_t reste = metadone[i].taille - total_ecrit;
            size_t a_lire;
            if(reste < sizeof(buf))
                a_lire = reste;
            else
                a_lire= sizeof(buf);

            nb_lu = read(fd_archive, buf, a_lire);
            if(nb_lu <= 0) {
                printf("Erreur: lecture archive interrompue\n");
                break;
            }
            
            nb_ecrit = write(fd_fichier, buf, nb_lu);
            if(nb_ecrit != nb_lu) {
                perror("Erreur ecriture fichier");
                break;
            }
            
            total_ecrit += nb_lu;
        }
        
        close(fd_fichier);
    }
    
    free(metadone);
    close(fd_archive);
    
    printf("Extraction terminee avec succes!\n");
}