#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>



#define LG_MESSAGE 256

void lire_heure(char *heure)
{
    FILE *fpipe;

    fpipe = popen("date '+%X'", "r");

    if (fpipe == NULL)
    {
        perror("popen");
        exit(-1);
    }

    fgets(heure, LG_MESSAGE, fpipe);
    pclose(fpipe);
}

void lire_date(char *date)
{
    FILE *fpipe;

    fpipe = popen("date '+%A %d %B %Y'", "r");

    if (fpipe == NULL)
    {
        perror("popen");
        exit(-1);
    }

    fgets(date, LG_MESSAGE, fpipe);
    pclose(fpipe);
}




int main(void) {

    int descripteurSocket; // descripteur du socket serveur pour l'écoute
    int descripteurSocketDialogue; // descripteur du socket serveur pour dialoguer avec le client
    
    struct sockaddr_in adresseClient; // structure du serveur pour stocké informations réseaux du client
    struct sockaddr_in sock_ipv4_tcp; // structure du serveu pour stocké informations réseaux du serveur
    
    int e_bind; // pour la gestion d'erreur du bind()
    int e_listen; // pour la gestion d'erreur de listen()
    ssize_t nbOctetsRecus; // pour la gestion d'erreur de recv()
    ssize_t nbOctetsEnvoyes;
    
    char messageRecu[LG_MESSAGE]; // espace mémoire de réception de la demande du client
    char messageEnvoye[LG_MESSAGE]; // espace mémoire pour répondre à la demande du client

    

    socklen_t longueurAdresse;
    
    descripteurSocket = socket( AF_INET, SOCK_STREAM, 0); 

    if (descripteurSocket < 0) { 
        perror("Erreur lors de la création de la socket");
        exit(EXIT_FAILURE);

    }

    memset(&sock_ipv4_tcp, 0, sizeof(sock_ipv4_tcp));

    // Remplir la structure
    sock_ipv4_tcp.sin_family = AF_INET;
    sock_ipv4_tcp.sin_port = htons(5000);
    sock_ipv4_tcp.sin_addr.s_addr = htonl(INADDR_ANY);

    // renseigner les informations réseaux au socket
    e_bind = bind(descripteurSocket, (struct  sockaddr *)&sock_ipv4_tcp, sizeof(sock_ipv4_tcp));

    if (e_bind < 0) {
        perror("erreur de bind");
        close(descripteurSocket);
        exit(EXIT_FAILURE);
    }

    // mise en écoute
    e_listen = listen(descripteurSocket, 5);

    if (e_listen < 0) {
        perror("erreur de listen");
        close(descripteurSocket);
        exit(EXIT_FAILURE);
    }

    printf("\nServeur en écoute sur le port 5000\n");
    

    // accept()
    while (1) // boucle pour rendre le serveur permanent
    {
        printf("\nEn attente d'un client...\n");
        printf("\nQuitter (CTRL + c)\n");

        longueurAdresse = sizeof(adresseClient);
        descripteurSocketDialogue = accept(descripteurSocket, (struct  sockaddr *)&adresseClient, &longueurAdresse);

        if (descripteurSocketDialogue < 0)
        {
            perror("le serveur n'a pas accepté la connexion du client");
            continue;   
        }

        // recv
        nbOctetsRecus = recv(descripteurSocketDialogue, messageRecu, sizeof(messageRecu)-1, 0);

        if (nbOctetsRecus < 0)
        {
            perror("Erreur de réception");
            close(descripteurSocketDialogue);
            continue;
        }
        
        else if (nbOctetsRecus == 0)
        {
            printf("Envoie terminé");
            close(descripteurSocketDialogue);
            continue;
        }

        else {
            messageRecu[nbOctetsRecus] = '\0';
            printf("\nMessage reçu : %s \nnombres d'octets : %zd\n", messageRecu, nbOctetsRecus);
        }
        
        // reponses
        if (strcmp(messageRecu, "heure") == 0)
        {
            lire_heure(messageEnvoye);
        }

        else if (strcmp(messageRecu, "date") == 0)
        {
            lire_date(messageEnvoye);
        }

        else {
            strcpy(messageEnvoye, "demande inconnue");
        }

        printf("\nRéponse : %s\n", messageEnvoye);

        // send()
        nbOctetsEnvoyes = send(descripteurSocketDialogue, messageEnvoye, strlen(messageEnvoye) + 1, MSG_NOSIGNAL);

        if (nbOctetsEnvoyes < 0)
        {
            perror("erreur d'envoie");
            close(descripteurSocketDialogue);
            continue;
        }
        
        printf("\nMessage envoyé : %s \nnombres d'octets : %zd\n", messageEnvoye, nbOctetsEnvoyes);
        printf("Envoie terminé");
        close(descripteurSocketDialogue);

    }

    close(descripteurSocket);
    return EXIT_SUCCESS;
}