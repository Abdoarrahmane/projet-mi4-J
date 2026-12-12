#ifndef UI_H
#define UI_H

#define SAISIE_OK 1
#define SAISIE_QUITTER 0

/* Affiche un titre entre deux lignes de '=' */
void afficherTitre(char *titre);

/* Demande un nombre entre min et max (redemande tant que la saisie est invalide).
   Renvoie SAISIE_OK et range le nombre dans *valeur,
   ou SAISIE_QUITTER si l'utilisateur tape 'q' (ou fin de saisie). */
int lireNombre(char *question, long min, long max, long *valeur);

#endif
