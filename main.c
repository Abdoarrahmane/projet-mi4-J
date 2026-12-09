#include<stdio.h>
#include<string.h>
#include "common.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"
#include "place_data.h"

/* Explique comment lancer le programme */

void afficheUtilisation(char *programme){
  fprintf(stederr, "Utilisation : %s <MODE> <fichier.csv>\n", programme);
  fprintf(stderr, "Modes disponibles :\n");
  fprintf(stderr, " YEAR_DATA         statistiques par annee\n");
  fprintf(stderr, " AGE_DATA          pyramide des ages\n");
  fprintf(stderr, " CRASH_DATA        recherche d'un accident\n");
  fprintf(stderr, " PLACE_DU_MORT     place des personnes decedees (bonus)\n");

}


int main(int argc, char *argv[]){



}
