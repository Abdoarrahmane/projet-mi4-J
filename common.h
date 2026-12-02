#ifndef COMMON_H
#define COMMON_H

/* Valeurs possibles des colonnes (0 = inconnu / non renseigne) */
#define USAGER_CONDUCTEUR 1
#define USAGER_PASSAGER   2
#define USAGER_PIETON     3

#define GRAVITE_INDEMNE 1
#define GRAVITE_TUE     2
#define GRAVITE_GRAVE   3
#define GRAVITE_LEGER   4

#define GENRE_MASCULIN 1
#define GENRE_FEMININ  2

/* Age : on suppose qu'au dela de 120 ans la donnee est fausse */
#define AGE_MAX     120
#define AGE_INCONNU 255

/* Affiche un message d'erreur et arrete le programme */
void erreurFatale(char* message);

/* Age de la victime lors de l'accident (AGE_INCONNU si la donnee est invalide) */
unsigned char calculerAge(unsigned short annee, unsigned short anneeNaissance);

/* Textes a afficher pour chaque valeur */
char* libelleUsager(unsigned char typeUsager);
char* libelleGenre(unsigned char genre);
char* libelleGravite(unsigned char gravite);
char* libelleTrajet(unsigned char trajet);

#endif
