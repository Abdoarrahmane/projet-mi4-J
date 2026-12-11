#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_reader.h"

#define TAILLE_LIGNE 256
#define ENTETE "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose"

/* Servent a indiquer le fichier et la ligne dans les messages d'erreur */
char* nomFichier = NULL;
int numeroLigne = 0;

/* Affiche une erreur (avec fichier et ligne) puis arrete le programme */
void erreurLigne(char* message)
{
    printf("Erreur dans \"%s\", ligne %d : %s\n", nomFichier, numeroLigne, message);
    exit(1);
}

FILE* ouvrirCsv(char* nom)
{
    FILE* f;
    char texte[TAILLE_LIGNE];

    nomFichier = nom;

    f = fopen(nom, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier \"%s\"\n", nom);
        exit(1);
    }

    /* La premiere ligne est l'en-tete */
    if (fgets(texte, TAILLE_LIGNE, f) == NULL) {
        printf("Erreur : le fichier \"%s\" est vide\n", nom);
        exit(1);
    }
    numeroLigne = 1;

    /* On compare seulement le debut : le '\n' final est ignore */
    if (strncmp(texte, ENTETE, strlen(ENTETE)) != 0) {
        erreurLigne("en-tete invalide");
    }
    return f;
}

int lireLigne(FILE* f, Ligne* l)
{
    char texte[TAILLE_LIGNE];
    char idVehicule[4];
    int annee, idCollision, place, typeUsager, gravite, genre, naissance, trajet;

    /* On lit une ligne, en sautant les lignes vides */
    do {
        if (fgets(texte, TAILLE_LIGNE, f) == NULL) {
            return 0;                       /* fin du fichier */
        }
        numeroLigne++;
    } while (texte[0] == '\n' || texte[0] == '\r');

    /* sscanf = comme scanf, mais on lit dans un texte au lieu du clavier.
       Il retourne le nombre de valeurs lues : on en attend 9. */
    if (sscanf(texte, "%d;%d;%3[^;];%d;%d;%d;%d;%d;%d",
               &annee, &idCollision, idVehicule, &place, &typeUsager,
               &gravite, &genre, &naissance, &trajet) != 9) {
        erreurLigne("ligne mal formee (9 colonnes attendues)");
    }

    /* Verification des valeurs avant de les ranger dans les petits types */
    if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
        erreurLigne("year invalide (entre 2005 et 2024 attendu)");
    }
    if (idCollision < 0 || idCollision > ID_COLLISION_MAX) {
        erreurLigne("collision_id invalide");
    }
    if (naissance < 0 || naissance > 9999) {
        erreurLigne("birth_year invalide");
    }

    /* Valeurs inconnues ou non relevees : on les range a 0 */
    if (place < 0 || place > 99)     place = 0;
    if (typeUsager < 1 || typeUsager > 3) typeUsager = 0;
    if (gravite < 1 || gravite > 4)  gravite = 0;
    if (genre < 1 || genre > 2)      genre = 0;
    if (trajet < 0 || trajet > 99)   trajet = 0;

    /* Remplissage de la structure */
    l->annee = annee;
    l->idCollision = idCollision;
    strcpy(l->idVehicule, idVehicule);
    l->place = place;
    l->typeUsager = typeUsager;
    l->gravite = gravite;
    l->genre = genre;
    l->anneeNaissance = naissance;
    l->trajet = trajet;
    return 1;
}