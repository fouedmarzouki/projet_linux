/* clientUDP.c : envoie n au serveur et affiche la reponse */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include "commun.h"

int main(int argc, char *argv[])
{
    int sock, n, i, recu;
    int tab[NMAX];
    struct sockaddr_in adr_serveur;
    struct hostent *hote;

    if (argc != 3) {
        printf("Usage : %s hote port\n", argv[0]);
        exit(1);
    }

    /* creation de la socket UDP */
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    /* trouver l'adresse IP du serveur */
    hote = gethostbyname(argv[1]);
    if (hote == NULL) {
        printf("Hote inconnu\n");
        exit(1);
    }

    /* adresse du serveur */
    adr_serveur.sin_family = AF_INET;
    adr_serveur.sin_port = htons(atoi(argv[2]));
    memcpy(&adr_serveur.sin_addr, hote->h_addr, hote->h_length);

    /* n aleatoire entre 1 et NMAX */
    srand(time(NULL));
    n = rand() % NMAX + 1;
    printf("Je demande %d nombres\n", n);

    /* envoyer n */
    sendto(sock, &n, sizeof(n), 0,
           (struct sockaddr *)&adr_serveur, sizeof(adr_serveur));

    /* recevoir la reponse */
    recu = recvfrom(sock, tab, sizeof(tab), 0, NULL, NULL);

    /* afficher */
    printf("Reponse du serveur :\n");
    for (i = 0; i < recu / sizeof(int); i++)
        printf("%d ", tab[i]);
    printf("\n");

    close(sock);
    return 0;
}
