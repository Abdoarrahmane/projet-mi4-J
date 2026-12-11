#include <stdio.h>
#include <stdlib.h>
#include "common.h"

/* Affiche l'erreur et quitte (pas besoin de liberer la memoire ici) */
void erreur(char* message)
{
    fprintf(stderr, "\n[ERREUR] %s\n", message);
    exit(1);
}

unsigned char calculerAge(int annee, int anneeNaissance)
{
    int age;

    /* anneeNaissance = 0 veut dire "non renseigne" ;
       une naissance apres l'accident est impossible */
    if (anneeNaissance == 0 || anneeNaissance > annee) {
        return AGE_INCONNU;
    }
    age = annee - anneeNaissance;
    if (age > AGE_MAX) {
        return AGE_INCONNU;
    }
    return (unsigned char)age;
}

char* libelleUsager(int typeUsager)
{
    if (typeUsager == USAGER_CONDUCTEUR) {
        return "Conducteur";
    }
    if (typeUsager == USAGER_PASSAGER) {
        return "Passager";
    }
    if (typeUsager == USAGER_PIETON) {
        return "Pieton";
    }
    return "Usager inconnu";
}

char* libelleGenre(int genre)
{
    if (genre == GENRE_HOMME) {
        return "Homme";
    }
    if (genre == GENRE_FEMME) {
        return "Femme";
    }
    return "Genre non releve";
}

char* libelleGravite(int gravite)
{
    if (gravite == GRAVITE_INDEMNE) {
        return "Indemne";
    }
    if (gravite == GRAVITE_TUE) {
        return "Tue";
    }
    if (gravite == GRAVITE_GRAVE) {
        return "Blesse grave";
    }
    if (gravite == GRAVITE_LEGER) {
        return "Blesse leger";
    }
    return "Gravite non renseignee";
}

char* libelleTrajet(int trajet)
{
    if (trajet == 0) {
        return "Non renseigne";
    }
    if (trajet == 1) {
        return "Domicile - travail";
    }
    if (trajet == 2) {
        return "Domicile - ecole";
    }
    if (trajet == 3) {
        return "Courses";
    }
    if (trajet == 4) {
        return "Deplacement professionnel";
    }
    if (trajet == 5) {
        return "Loisirs";
    }
    return "Autre";
}