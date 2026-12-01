#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "csv_reader.h"

#define LINE_SIZE 256
#define NB_FIELDS 9

static const char EXPECTED_HEADER[] =
    "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose";

/* Variables du module : elles servent a donner le numero de ligne dans les erreurs */
static const char *file_name = NULL;
static unsigned long line_number = 0;
static unsigned long data_rows = 0;

/* Arrete le programme avec un message qui indique le fichier et la ligne */
static void line_error(const char *problem)
{
    char message[300];

    snprintf(message, sizeof(message), "fichier \"%s\", ligne %lu : %s",
             file_name, line_number, problem);
    fatal_error(message);
}

/* Enleve le '\n' (et le '\r' des fichiers Windows) a la fin de la ligne */
static void remove_newline(char *line)
{
    size_t length = strlen(line);

    if (length > 0 && line[length - 1] == '\n') {
        line[length - 1] = '\0';
        length--;
    }
    if (length > 0 && line[length - 1] == '\r') {
        line[length - 1] = '\0';
    }
}

/* Convertit un champ en nombre (uniquement des chiffres, valeur <= max).
   Si le champ est invalide, le programme s'arrete. */
static unsigned long read_number(const char *text, unsigned long max, const char *column)
{
    unsigned long result = 0;
    char problem[80];
    int i;

    snprintf(problem, sizeof(problem), "colonne %s invalide", column);

    if (text[0] == '\0') {
        line_error(problem);            /* champ vide */
    }
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            line_error(problem);        /* pas un chiffre */
        }
        result = result * 10 + (unsigned long)(text[i] - '0');
        if (result > max) {
            line_error(problem);        /* trop grand */
        }
    }
    return result;
}

/* Coupe la ligne en 9 champs : chaque ';' est remplace par '\0'
   et fields[i] pointe sur le debut du champ i. */
static void split_fields(char *line, char *fields[])
{
    int count = 1;
    int i;

    fields[0] = line;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ';') {
            if (count == NB_FIELDS) {
                line_error("trop de colonnes (9 attendues)");
            }
            line[i] = '\0';
            fields[count] = &line[i + 1];
            count++;
        }
    }
    if (count != NB_FIELDS) {
        line_error("pas assez de colonnes (9 attendues)");
    }
}

FILE *csv_open(const char *path)
{
    FILE *file;
    char line[LINE_SIZE];
    char *header;

    file_name = path;
    line_number = 0;
    data_rows = 0;

    file = fopen(path, "r");
    if (file == NULL) {
        fatal_error("impossible d'ouvrir le fichier de donnees");
    }

    /* Premiere ligne = en-tete */
    if (fgets(line, sizeof(line), file) == NULL) {
        fatal_error("le fichier est vide");
    }
    line_number = 1;
    remove_newline(line);

    /* On ignore un eventuel BOM UTF-8 (3 octets speciaux au debut de certains fichiers) */
    header = line;
    if ((unsigned char)header[0] == 0xEF && (unsigned char)header[1] == 0xBB
        && (unsigned char)header[2] == 0xBF) {
        header = header + 3;
    }
    if (strcmp(header, EXPECTED_HEADER) != 0) {
        fatal_error("en-tete invalide, attendu : "
                    "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose");
    }
    return file;
}

int csv_read_row(FILE *file, CsvRow *row)
{
    char line[LINE_SIZE];
    char *fields[NB_FIELDS];
    unsigned long value;
    int length, i;

    /* On lit jusqu'a trouver une ligne non vide */
    while (1) {
        if (fgets(line, sizeof(line), file) == NULL) {
            if (ferror(file)) {
                fatal_error("erreur de lecture du fichier");
            }
            if (data_rows == 0) {
                fatal_error("le fichier ne contient aucune donnee");
            }
            return 0;                   /* fin du fichier */
        }
        line_number++;

        /* Pas de '\n' et pas la fin du fichier : la ligne depasse le buffer */
        if (strchr(line, '\n') == NULL && !feof(file)) {
            line_error("ligne trop longue (fichier invalide)");
        }
        remove_newline(line);
        if (line[0] != '\0') {
            break;
        }
    }

    split_fields(line, fields);

    /* year */
    value = read_number(fields[0], 9999, "year");
    if (value < YEAR_MIN || value > YEAR_MAX) {
        line_error("colonne year invalide (valeur entre 2005 et 2024 attendue)");
    }
    row->year = (uint16_t)value;

    /* collision_id */
    row->collision_id = (uint32_t)read_number(fields[1], MAX_COLLISION_ID, "collision_id");

    /* vehicle_id : 1 a 3 caracteres (lettres ou chiffres) */
    length = (int)strlen(fields[2]);
    if (length == 0 || length >= VEHICLE_ID_SIZE) {
        line_error("colonne vehicle_id invalide (1 a 3 caracteres)");
    }
    for (i = 0; i < length; i++) {
        if (!isalnum((unsigned char)fields[2][i])) {
            line_error("colonne vehicle_id invalide (caractere interdit)");
        }
    }
    strcpy(row->vehicle_id, fields[2]);

    /* location */
    row->location = (uint8_t)read_number(fields[3], 255, "location");

    /* user_type : une valeur inconnue devient 0 */
    value = read_number(fields[4], 255, "user_type");
    row->user_type = (value <= USER_PEDESTRIAN) ? (uint8_t)value : USER_UNKNOWN;

    /* severity : une valeur inconnue devient 0 */
    value = read_number(fields[5], 255, "severity");
    row->severity = (value <= SEVERITY_LIGHT) ? (uint8_t)value : SEVERITY_UNKNOWN;

    /* gender : "autre si non releve" donc inconnu = 0 */
    value = read_number(fields[6], 255, "gender");
    row->gender = (value <= GENDER_FEMALE) ? (uint8_t)value : GENDER_UNKNOWN;

    /* birth_year */
    row->birth_year = (uint16_t)read_number(fields[7], 9999, "birth_year");

    /* purpose : -1 ou 0 = non renseigne (on stocke 0), au dela de 99 on limite a 99 */
    if (fields[8][0] == '-') {
        read_number(fields[8] + 1, 1000000, "purpose");   /* on verifie juste que c'est un nombre */
        row->purpose = 0;
    } else {
        value = read_number(fields[8], 1000000, "purpose");
        row->purpose = (value > 99) ? 99 : (uint8_t)value;
    }

    data_rows++;
    return 1;
}
