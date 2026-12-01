#include <stdio.h>
#include <stdlib.h>
#include "common.h"

/* Affiche l'erreur et quitte (pas besoin de liberer la memoire ici) */
void fatal_error(const char *message)
{
    fprintf(stderr, "\n[ERREUR] %s\n", message);
    exit(EXIT_FAILURE);
}

uint8_t compute_age(uint16_t year, uint16_t birth_year)
{
    int age;

    /* birth_year = 0 (0000 dans le fichier) veut dire "non renseigne" */
    if (birth_year == 0 || birth_year > year) {
        return AGE_UNKNOWN;
    }
    age = year - birth_year;
    if (age > MAX_AGE) {
        return AGE_UNKNOWN;
    }
    return (uint8_t)age;
}

const char *user_type_label(uint8_t user_type)
{
    if (user_type == USER_DRIVER) {
        return "Conducteur";
    }
    if (user_type == USER_PASSENGER) {
        return "Passager";
    }
    if (user_type == USER_PEDESTRIAN) {
        return "Pieton";
    }
    return "Usager inconnu";
}

const char *gender_label(uint8_t gender)
{
    if (gender == GENDER_MALE) {
        return "Homme";
    }
    if (gender == GENDER_FEMALE) {
        return "Femme";
    }
    return "Genre non releve";
}

const char *severity_label(uint8_t severity)
{
    if (severity == SEVERITY_UNHURT) {
        return "Indemne";
    }
    if (severity == SEVERITY_KILLED) {
        return "Tue";
    }
    if (severity == SEVERITY_SERIOUS) {
        return "Blesse grave";
    }
    if (severity == SEVERITY_LIGHT) {
        return "Blesse leger";
    }
    return "Gravite non renseignee";
}

const char *purpose_label(uint8_t purpose)
{
    switch (purpose) {
        case 0:  return "Non renseigne";
        case 1:  return "Domicile - travail";
        case 2:  return "Domicile - ecole";
        case 3:  return "Courses";
        case 4:  return "Deplacement professionnel";
        case 5:  return "Loisirs";
        default: return "Autre";
    }
}
