# Lab Socket TCP

Projet d'apprentissage de la programmation réseau en langage C sous Linux.

## Objectif

Comprendre et mettre en pratique les communications TCP/IP à travers une architecture client-serveur utilisant les sockets.

## Notions abordées

- Création et configuration des sockets.
- Adressage IPv4 et gestion des ports.
- Communication client-serveur.
- Envoi et réception de données.
- Gestion des connexions et des erreurs.
- Traitement séquentiel de plusieurs clients.

## Fonctionnalités

Le serveur permet à un client de demander la date ou l'heure de la machine distante.

## Compilation

```bash
gcc -Wall -Wextra serveur.c -o serveur
```

## Exécution

Lancement du serveur :

```bash
./serveur
```

Test avec Netcat :

```bash
printf 'heure\0' | nc 127.0.0.1 5000
printf 'date\0' | nc 127.0.0.1 5000
```

## Technologies

- Langage C
- Linux
- TCP/IP
- API Berkeley Sockets
- GCC

## Contexte

Projet d'entraînement réalisé dans le cadre de ma deuxième année de BUT Informatique, en préparation d'un projet de bataille navale en réseau.