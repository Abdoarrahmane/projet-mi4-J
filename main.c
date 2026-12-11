#include <stdio.h>
#include <string.h>
#include "common.h"
#include "year_data.h"
/* A decommenter quand ces modules seront dans le projet :
#include "age_data.h"
#include "crash_data.h"
*/

/* Explique comment lancer le programme */
void afficherUtilisation(char* programme)
{
    fprintf(stderr, "Utilisation : %s <MODE> <fichier.csv>\n", programme);
    fprintf(stderr, "Modes disponibles :\n");
    fprintf(stderr, "  YEAR_DATA    statistiques par annee\n");
    fprintf(stderr, "  AGE_DATA     pyramide des ages\n");
    fprintf(stderr, "  CRASH_DATA   recherche d'un accident\n");
}

int main(int argc, char* argv[])
{
    /* argv[0] = nom du programme, argv[1] = mode, argv[2] = fichier */
    if (argc != 3) {
        afficherUtilisation(argv[0]);
        erreur("il faut exactement 2 arguments : le mode et le fichier de donnees");
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        modeYearData(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        /* modeAgeData(argv[2]);   <- a decommenter */
        erreur("le mode AGE_DATA n'est pas encore disponible");
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        /* modeCrashData(argv[2]); <- a decommenter */
        erreur("le mode CRASH_DATA n'est pas encore disponible");
    } else {
        afficherUtilisation(argv[0]);
        erreur("mode inconnu (modes possibles : YEAR_DATA, AGE_DATA, CRASH_DATA)");
    }
    return 0;
}
