#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

/* Plage d'annees geree par le programme (donnees de 2005 a 2024) */
#define YEAR_MIN 2005
#define YEAR_MAX 2024
#define YEAR_COUNT (YEAR_MAX - YEAR_MIN + 1)

/* Limites des donnees lues dans le fichier */
#define MAX_COLLISION_ID 99999999UL   /* 8 chiffres maximum */
#define MAX_AGE 150                   /* au dela, l'age est considere inconnu */
#define AGE_UNKNOWN 255
#define VEHICLE_ID_SIZE 4             /* 3 caracteres + '\0' */

/* Types d'usagers (colonne user_type), 0 = inconnu */
enum UserType {
    USER_UNKNOWN = 0,
    USER_DRIVER = 1,
    USER_PASSENGER = 2,
    USER_PEDESTRIAN = 3
};

/* Gravites (colonne severity), 0 = inconnue */
enum Severity {
    SEVERITY_UNKNOWN = 0,
    SEVERITY_UNHURT = 1,
    SEVERITY_KILLED = 2,
    SEVERITY_SERIOUS = 3,
    SEVERITY_LIGHT = 4
};

/* Genres (colonne gender), 0 = non releve */
enum Gender {
    GENDER_UNKNOWN = 0,
    GENDER_MALE = 1,
    GENDER_FEMALE = 2
};

/* Emplacements (colonne location) utiles pour le programme */
#define LOCATION_DRIVER 1
#define LOCATION_FRONT_PASSENGER 2

/* Affiche un message d'erreur sur stderr puis arrete le programme */
void fatal_error(const char *message);

/* Calcule l'age lors de l'accident, renvoie AGE_UNKNOWN si impossible */
uint8_t compute_age(uint16_t year, uint16_t birth_year);

/* Textes affiches a l'utilisateur */
const char *user_type_label(uint8_t user_type);
const char *gender_label(uint8_t gender);
const char *severity_label(uint8_t severity);
const char *purpose_label(uint8_t purpose);

#endif
