/* serveurTCP.c : etape 1 - monoclient / monoservice
   Le serveur envoie la date et l'heure au client */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    int sock, sock_client;
    struct sockaddr_in adr_serveur, adr_client;
    socklen_t lg = sizeof(adr_client);
    char demande[10];
    char reponse[100];
    time_t t;
    struct tm *info;

    if (argc != 2) {
        printf("Usage : %s port\n", argv[0]);
        exit(1);
    }

    /* creation de la socket TCP */
    sock = socket(AF_INET, SOCK_STREAM, 0);

    /* adresse du serveur */
    adr_serveur.sin_family = AF_INET;
    adr_serveur.sin_port = htons(atoi(argv[1]));
    adr_serveur.sin_addr.s_addr = INADDR_ANY;

    /* attacher la socket au port */
    if (bind(sock, (struct sockaddr *)&adr_serveur, sizeof(adr_serveur)) < 0) {
        perror("Erreur bind");
        exit(1);
    }

    /* mettre la socket en ecoute */
    listen(sock, 5);
    printf("Serveur TCP en attente sur le port %s...\n", argv[1]);

    while (1) {
        /* accepter un client */
        sock_client = accept(sock, (struct sockaddr *)&adr_client, &lg);
        printf("Un client s'est connecte\n");

        /* lire la demande */
        read(sock_client, demande, sizeof(demande));

        /* preparer la date et l'heure */
        time(&t);
        info = localtime(&t);
        strftime(reponse, sizeof(reponse), "%d/%m/%Y %H:%M:%S", info);

        /* envoyer la reponse */
        write(sock_client, reponse, strlen(reponse) + 1);

        close(sock_client);
    }

    close(sock);
    return 0;
}
