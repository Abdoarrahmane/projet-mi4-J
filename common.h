#ifndef COMMON_H
#define COMMON_H

/* Annees gerees par le programme (donnees de 2005 a 2024) */
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)

/* Limites des donnees lues dans le fichier */

#define ID_COLLISION_MAX 99999999 /* 8 chiffres maximum */
#define AGE_MAX     150  /* au dela, l'age est considere inconnu */
#define AGE_INCONNU     255 
#define TAILLE_ID_VEHICULE 4 /* 3 caracteres +'/0' */


/*Types d'usagers (colonne user_type), 0 = inconnu */
#define USAGER_INCONNUE 0
#define USAGER_CONDUCTEUR 1
#define USAGER_PASSAGER 2
#define USAGER_PIETON 3




/*Gravites (colonne severity), 0 = inconnue */
#define GRAVITE_INCONNUE 0
#define GRAVITE_INDEMNE 1
#define GRAVITE_TUE 2
#define GRAVITE_GRAVE 3
#define GRAVITE_LEGER 4



/*Genres (colonne gender), 0 = non releve */
#define GENRE_INCONNU 0
#define GENRE_HOMME 1
#define GENRE_FEMME  2

/* Emplacements (colonne location) utiles pour le programme */
#define PLACE_CONDUCTEUR 1
#define PLACE_PASSAGER_AVANT 2


/* Affiche un message d'erreur et arrete le programme */
void erreur(char* message);

/* Calcule l'age lors de l'accident, renvoie AGE_INCONNU si impossible */
unsigned char calculerAge(int annee, int anneeNaissance);

/* Textes a afficher pour chaque valeur */
char* libelleUsager(int typeUsager);
char* libelleGenre(int genre);
char* libelleGravite(int gravite);
char* libelleTrajet(int trajet);

#endif
