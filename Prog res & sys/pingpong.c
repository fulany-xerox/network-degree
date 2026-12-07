#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>

//pour tester : nc 0.0.0.0 port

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
    printf("Creation de la socket ok\n");

    //init de la struct de nommage du server
    struct sockaddr_in addrServer;
    memset(&addrServer, 0, sizeof(struct sockaddr_in));

    addrServer.sin_family = AF_INET;
    addrServer.sin_port = htons(atoi(argv[1]));
    addrServer.sin_addr.s_addr = inet_addr("0.0.0.0");

    //nommage du server avec bind
    int result = bind(socketServer, (struct sockaddr*) &addrServer, sizeof(addrServer));

    if(result==-1){
        perror("Error de bind");
        exit(1);
    }

    printf("Execution de bind success\n");

    result = listen(socketServer, 5);
    if(result==-1){
        perror("Error de Listen");
        exit(1);
    }

    printf("Execution de listen success\n");


    //accept


    //adresse du client distant
    struct sockaddr_in addrClient;
    //taille de l adress du client distant
    int tailleAddrClient = sizeof(addrClient);
    //socket secondaire
    int socketClientDistant = accept(socketServer, (struct sockaddr*) &addrClient, &tailleAddrClient);

    if(socketClientDistant == -1){
        perror("socketClientDistant error");
        exit(1);
    }

    printf("Connexion du client %s:%d reussie\n", inet_ntoa(addrClient.sin_addr), ntohs(addrClient.sin_port));
    
    char buffReceive[100]={0};
    char buffSend[100] = "pong";

    int nbRcv;
    int nbSend;

    while(1){    
        nbSend = send(socketClientDistant, buffSend, 10*sizeof(char), 0);

        nbRcv = recv(socketClientDistant, buffReceive, 10*sizeof(char), 0);
        printf("%s <-- %s : %s (%d)Bites\n", inet_ntoa(addrServer.sin_addr), inet_ntoa(addrClient.sin_addr), buffReceive, nbRcv );
        
    }
    return 0;
}