#ifndef CSV_READER_H
#define CSV_READER_H

#include <stdio.h>
#include "common.h"

/* Une ligne du fichier CSV = une victime.
   On choisit les plus petits types possibles pour economiser la memoire. */
typedef struct
{
    unsigned short annee;                   /* year           */
    unsigned int idCollision;               /* collision_id   */
    char idVehicule[TAILLE_ID_VEHICULE];    /* vehicle_id     */
    unsigned char place;                    /* location       */
    unsigned char typeUsager;               /* user_type      : 0 = inconnu, 1 conducteur, 2 passager, 3 pieton */
    unsigned char gravite;                  /* severity       : 0 = inconnu, 1 indemne, 2 tue, 3 grave, 4 leger */
    unsigned char genre;                    /* gender         : 0 = inconnu, 1 masculin, 2 feminin */
    unsigned short anneeNaissance;          /* birth_year     */
    unsigned char trajet;                   /* purpose        : 0 = non renseigne */
} Ligne;

/* Ouvre le fichier et verifie l'en-tete. Arrete le programme en cas de probleme. */
FILE* ouvrirCsv(char* nom);

/* Lit la ligne suivante dans *l.
   Retourne 1 si une ligne a ete lue, 0 si on est a la fin du fichier. */
int lireLigne(FILE* f, Ligne* l);

#endif