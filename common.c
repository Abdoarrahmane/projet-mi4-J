#include <stdio.h>
#include <stdlib.h>
#include "common.h"

/* Affiche l'erreur et quitte (pas besoin de liberer la memoire ici) */
void erreurFatale(char* message)
{
    printf("\n[ERREUR] %s\n", message);
    exit(1);
}

unsigned char calculerAge(unsigned short annee, unsigned short anneeNaissance)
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

char* libelleUsager(unsigned char typeUsager)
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

char* libelleGenre(unsigned char genre)
{
    if (genre == GENRE_MASCULIN) {
        return "Homme";
    }
    if (genre == GENRE_FEMININ) {
        return "Femme";
    }
    return "Genre non releve";
}

char* libelleGravite(unsigned char gravite)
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

char* libelleTrajet(unsigned char trajet)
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
