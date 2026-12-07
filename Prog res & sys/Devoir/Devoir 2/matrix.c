#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <getopt.h>


int** creer_matrice(unsigned int dim)
{
	int **m = NULL;
	int i,j;
	m = (int**)malloc(dim * sizeof(int*));
	for(i = 0; i < dim; i++)
	{
		m[i] = (int*)malloc(dim * sizeof(int));
	}
	srand(time(NULL));
	for(i = 0; i < dim; i++)
	{
		for(j = 0; j < dim; j++)
		{
			m[i][j] = rand();
		}
	}
	return m;
}

void afficher_matrice(int** m, unsigned int dim)
{
	if(m)
	{
		int i,j;
		for(i = 0; i < dim; i++)
		{
			for(j = 0; j < dim; j++)
			{
				printf("%-10d   ",m[i][j]);
			}
			printf("\n");
		}
	}
}



void liberer_matrice(int** m, unsigned int dim)
{
	if(m)
	{
		int i, j;
		for(i = 0; i < dim; i++)
		{
			if(m[i]) 
				free(m[i]);
		}
		free(m);
	}
}

void afficher_matrice_binaire(int fd, unsigned int dim)
{
    int nombre, i, j;
    for(i = 0; i < dim; i++)
    {
        for(j = 0; j < dim; j++)
        {
            if( read(fd, &nombre, sizeof(int)) > 0 )
                printf("%-10d   ",nombre);
        }
        printf("\n");
    }
}
void afficher_matrice_texte(int fd, unsigned int dim)
{
    int i,j;
    char caractere;
    char *buff = malloc(25 * sizeof(char));
	int nb = 1;
    for(i = 0; i < dim; i++)
    {
        for(j = 0; j < dim; j++)
        {
			
            while(read(fd, &caractere, sizeof(char)) > 0 )
            {		
                if(isdigit(caractere)) // vérifer si on a un chiffre
                {
                    sprintf(buff + strlen(buff), "%c",caractere);
                }
                else  // retour à la ligne ou espace
                {
                    printf("%-10s   ",buff);
                    memset(buff, 0, 25);
                    break;
                }
            }
        }
        printf("\n");
    }
    free(buff);
}

void sauvegarder_matrice_binaire(int **m, int fd, unsigned int dim)
{
    int nombre, i, j;
    for(i = 0; i < dim; i++)
    {
        for(j = 0; j < dim; j++)
        {
            nombre = m[i][j];
            if( write(fd, &nombre, sizeof(int)) == -1 )
            {
                perror("Erreur d'ecriture");
                exit(-1);
            }
        }
    }
}
	
void sauvegarder_matrice_texte(int **m, int fd, unsigned int dim)
{
    int i,j;
    for(i = 0; i < dim; i++)
    {
        for(j = 0; j < dim; j++)
        {
            char buff[20]; 
			int n;
            if(j != dim-1)
                n = sprintf(buff, "%d ",m[i][j]);
            else
                n = sprintf(buff, "%d\n",m[i][j]);
            if( write(fd, buff, n) == -1 )
            {
                perror("Erreur d'ecriture");
                exit(-1);
            }
        }
    }
}


int main(int argc, char *argv[])
{
	if(argc < 2)
	{
		printf("Erreur: nombre d'argument insuffisant\n");
		printf("Usage: ./%s [-c] [-a] [-d dimension] [-b] [-t] [-f nomfichier]\n",argv[0]);
		return 0;
	}
	int opt;
	unsigned int dim = 10;
	int c_existe = 0;
	int a_existe = 0;
	int b_existe = 0;
	int t_existe = 0;

	char *nomfichier=NULL;
	

	while( (opt = getopt(argc, argv, ":cad:btf:")) != -1 )
	{
		switch(opt)
		{
			case 'c': 
				c_existe = 1;
				break;
			case 'a': 
				a_existe = 1;
				break;
			case 'd': 
				dim = atoi(optarg);
				break;
			case 'b': 
				b_existe = 1;
				break;
			case 't': 
				t_existe = 1;
				break;
			case 'f':
				nomfichier = strdup(optarg);
				break;
			case ':': 
				printf("Erreur: l'option %c requiere un argument\n",optopt);
				break;
			case '?': 
				printf("Erreur: option %c inconnues \n",optopt);
				break;
		}
	}

	if(nomfichier)
	{
		if(t_existe && b_existe)
		{
			printf("Erreur: le traitement simultané de binaire et texte est impossible \n");
		}
		else
		{
        int i,j;
        int fd;
		if(!c_existe)
		{
			fd = open(nomfichier, O_RDONLY);
			if(fd == -1)
			{
				perror("Erreur lors de l'ouverture du fichier:");
				return 0;
			}
        }
        else
        {
			printf("\n MATRIX m création\n\n\n");
			int **m = creer_matrice(dim);

			afficher_matrice(m, dim);

            fd = open(nomfichier, O_RDWR|O_TRUNC|O_CREAT, S_IRUSR|S_IWUSR|S_IRGRP|S_IROTH);
			if(fd == -1)
			{
				perror("Erreur d'ouverture du fichier\n");
				return 0;
			}
			if(b_existe)
			{
				sauvegarder_matrice_binaire(m, fd, dim);
			}
			else
			{
				sauvegarder_matrice_texte(m, fd, dim);
			}
        }
		if(a_existe)
		{
			lseek(fd, 0, SEEK_SET); 
			printf("\n Affichage du contenu du fichier %s \n \n",nomfichier);
			if(t_existe)
			{
				afficher_matrice_texte(fd, dim);
			}
			else
			{
				afficher_matrice_binaire(fd, dim);
			}
		}
		close(fd);
        }
    }
	else
		printf("Erreur: pas de fichier \n");

	return 0;
}