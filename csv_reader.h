#ifndef CSV_READER_H
#define CSV_READER_H

#include <stdio.h>
#include <stdint.h>
#include "common.h"

/* Une ligne du fichier = une victime d'un accident */
typedef struct {
    uint16_t year;
    uint32_t collision_id;
    char vehicle_id[VEHICLE_ID_SIZE];
    uint8_t location;
    uint8_t user_type;
    uint8_t severity;
    uint8_t gender;
    uint16_t birth_year;
    uint8_t purpose;
} CsvRow;

/* Ouvre le fichier et verifie la ligne d'en-tete.
   Arrete le programme avec un message explicite en cas de probleme. */
FILE *csv_open(const char *path);

/* Lit la ligne suivante (une seule ligne en memoire a la fois).
   Renvoie 1 si une ligne a ete lue dans *row, 0 si on est a la fin du fichier.
   Arrete le programme si la ligne est invalide. */
int csv_read_row(FILE *file, CsvRow *row);

#endif
