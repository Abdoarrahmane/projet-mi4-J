#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "csv.h"

/* Nombre d'annees traitees (2005 a 2024 comprises) = 20 cases */
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)

/* Statistiques d'une annee */
typedef struct
{
    unsigned int nbAccidents;      /* nombre d'accidents */
    unsigned int nbVictimes;       /* nombre de victimes (toutes gravites) */
    unsigned int nbGravite[5];     /* victimes par gravite : indice 0 = non renseigne,
                                      1 = indemne, 2 = tue, 3 = grave, 4 = leger */
} StatAnnee;

/* Mode YEAR_DATA : lit le fichier, puis affiche un menu pour consulter les annees */
void lancerYearData(char* nomFichier);

#endif
