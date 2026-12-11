#include <stdio.h>
#include "year_data.h"
#include "csv_reader.h"
#include "common.h"

/* Met toutes les cases du tableau a 0 */
void initialiserStats(StatAnnee stats[])
{
    int i, g;

    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].nbAccidents = 0;
        stats[i].nbVictimes = 0;
        for (g = 0; g < 5; g++) {
            stats[i].nbGravite[g] = 0;
        }
    }
}

/* Lit tout le fichier et remplit le tableau (une case par annee).
   Une ligne = une victime. Les lignes d'un meme accident se suivent dans le fichier :
   on compte donc un nouvel accident quand (annee, idAccident) change. */
void remplirStats(StatAnnee stats[], char* nomFichier)
{
    FILE* f;
    Ligne l;
    int premiereLigne = 1;
    unsigned short anneePrec = 0;
    unsigned int idPrec = 0;
    int indice;

    f = ouvrirCsv(nomFichier);
    while (lireLigne(f, &l)) {
        indice = l.annee - ANNEE_MIN;       /* 2005 -> case 0, 2024 -> case 19 */

        if (premiereLigne || l.annee != anneePrec || l.idCollision != idPrec) {
            stats[indice].nbAccidents++;
            anneePrec = l.annee;
            idPrec = l.idCollision;
            premiereLigne = 0;
        }
        stats[indice].nbVictimes++;
        stats[indice].nbGravite[l.gravite]++;
    }
    fclose(f);
}

/* Affiche les statistiques d'une annee */
void afficherAnnee(StatAnnee stats[], int annee)
{
    StatAnnee* s = &stats[annee - ANNEE_MIN];
    int g;

    printf("\n===== Statistiques %d =====\n", annee);
    printf("Accidents : %u\n", s->nbAccidents);
    printf("Victimes  : %u\n", s->nbVictimes);
    for (g = 1; g <= 4; g++) {
        printf("  %-12s : %u\n", libelleGravite(g), s->nbGravite[g]);
    }
    if (s->nbGravite[0] > 0) {
        printf("  %-12s : %u\n", "Non renseigne", s->nbGravite[0]);
    }
}

/* Lit un entier au clavier. Retourne 0 si fin de saisie (Ctrl+D),
   -1 si ce n'est pas un nombre. */
int lireChoix(void)
{
    int choix;
    int c;
    int resultat;

    resultat = scanf("%d", &choix);
    if (resultat == EOF) {
        return 0;                       /* fin de saisie */
    }
    if (resultat == 0) {
        /* Ce n'est pas un nombre : on vide la ligne pour ne pas boucler a l'infini */
        c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        return -1;
    }
    return choix;
}

void modeYearData(char* nomFichier)
{
    StatAnnee stats[NB_ANNEES];     /* tableau statique : une case par annee */
    int choix;

    initialiserStats(stats);
    remplirStats(stats, nomFichier);

    do {
        printf("\nAnnee a consulter (%d a %d, 0 pour quitter) : ", ANNEE_MIN, ANNEE_MAX);
        choix = lireChoix();
        if (choix >= ANNEE_MIN && choix <= ANNEE_MAX) {
            afficherAnnee(stats, choix);
        } else if (choix != 0) {
            printf("Choix invalide.\n");
        }
    } while (choix != 0);
    printf("Au revoir.\n");
}