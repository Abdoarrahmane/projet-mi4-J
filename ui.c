#include <stdio.h>
#include <string.h>
#include "ui.h"

#define LARGEUR_TITRE 56
#define TAILLE_SAISIE 64

void afficherTitre(char *titre)
{
    int i;

    printf("\n");
    for (i = 0; i < LARGEUR_TITRE; i++) {
        printf("=");
    }
    printf("\n  %s\n", titre);
    for (i = 0; i < LARGEUR_TITRE; i++) {
        printf("=");
    }
    printf("\n");
}

int lireNombre(char *question, long min, long max, long *valeur)
{
    char saisie[TAILLE_SAISIE];
    char reste;
    long nombre;
    int c;

    while (1) {
        printf("%s", question);
        fflush(stdout);

        /* fgets lit au maximum TAILLE_SAISIE - 1 caracteres : pas de depassement possible */
        if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL) {
            printf("\n");
            return SAISIE_QUITTER;          /* fin de la saisie (Ctrl+D) */
        }

        /* Si la ligne n'a pas de '\n', elle etait trop longue : on vide le reste */
        if (strchr(saisie, '\n') == NULL) {
            c = getchar();
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        /* 'q' (ou 'Q') seul sur la ligne = quitter */
        if ((saisie[0] == 'q' || saisie[0] == 'Q') && (saisie[1] == '\n' || saisie[1] == '\0')) {
            return SAISIE_QUITTER;
        }

        /* sscanf renvoie 1 si on a lu un nombre et rien d'autre derriere
           (si il y avait des lettres apres, %c en lirait une et renverrait 2) */
        if (sscanf(saisie, "%ld %c", &nombre, &reste) == 1 && nombre >= min && nombre <= max) {
            *valeur = nombre;
            return SAISIE_OK;
        }
        printf("  Saisie invalide : entrez un nombre entre %ld et %ld (q pour quitter).\n", min, max);
    }
}
