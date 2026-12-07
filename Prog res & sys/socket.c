#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <netinet/ip.h> /* superset of previous */
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>          
#include <sys/socket.h>


int main(int argc, char* argv[]){
    if(argc<2){
        printf("Nombre d arguments insuffisants\n");
        printf("usage : %s adresse ip numero_port port\n", argv[0]);
        return 0;
    }
    int socketServer = socket(AF_INET, SOCK_STREAM, 0);
    if(socketServer == -1){
        perror("Socket TCP error in creation");
        return 0;
    }

    printf("Creation de la socket .................................. [OK]\n");
    //Preparation de la structure sockaddr_in

    struct sockaddr_in addrServer;
    
    memset(&addrServer, 0, sizeof(struct sockaddr_in));
    addrServer.sin_family = AF_INET;
    addrServer.sin_port=atoi(argv[2]);
    addrServer.sin_addr.s_addr=inet_addr(argv[1]);

    //sprintf("Initialisation de l'adresse avec succes %s:%d \n",inet_ntoa(addrClient.sin_addr), ntohs(addrClient.sin_port));
    
    //Etape 3 : Nommage de la socket avec bind

    int result = bind(socketServer,
        (struct sockaddr_in*) &addrServer, 
        sizeof(struct  sockaddr_in)
        );
   
    if(result==-1){
        perror("Error de bind");
        return 0;
    }

    printf("Execution de bind success .....................................[OK]\n");

    //Etape 4 : listen
    result = listen(socketServer, 5);
    if(result==-1){
        perror("Error de Listen");
        return 0;
    }
    printf("Execution de listen success\n");
    //Etape 5 : Acceptation des connexions avec accept

    struct sockaddr_in addrClient;

    int tailleAddrClient = sizeof(addrClient);

    int socketClient = accept(socketServer, (struct sockaddr*) &addrClient, &tailleAddrClient);

    if(socketClient == -1){
        perror("Erreur de l'appel de la focntion accept\n");
        return 0;
    }

    printf("Le client connecté est  %s:%d reussie\n",inet_ntoa(addrClient.sin_addr), ntohs(addrClient.sin_port)  );

    close(socketClient);
    close(socketServer);

    return 0;}