#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"
#include "csv_reader.h"
#include "common.h"
#include "ui.h"

#define NB_TRANCHES_MAX (AGE_MAX + 1)   /* nombre maximum de tranches d'age */
#define LARGEUR_BARRE 30                /* largeur maximale d'une barre */

/* Un chainon = un age.
   compteurs[type][genre] = nombre de victimes de cet age
   (type : 0 inconnu, 1 conducteur, 2 passager, 3 pieton / genre : 0 inconnu, 1 homme, 2 femme) */
typedef struct chainonAge {
    int age;
    unsigned int compteurs[4][3];
    struct chainonAge *suivant;
} ChainonAge;

/* Reglages choisis par l'utilisateur */
typedef struct {
    int parGenre;       /* 1 = pyramide hommes/femmes, 0 = repartition par type */
    int filtreType;     /* 0 = tous, sinon 1 conducteur / 2 passager / 3 pieton */
    int filtreGenre;    /* 0 = tous, sinon 1 homme / 2 femme */
    int tailleTranche;  /* taille des tranches d'age : 1, 5 ou 10 */
} Vue;

/* ---------- Liste chainee des ages (triee par age croissant) ---------- */

/* Cree un chainon pour cet age, avec tous les compteurs a 0 */
ChainonAge *creationChainonAge(int age)
{
    ChainonAge *c = malloc(sizeof(ChainonAge));
    int i, j;

    if (c == NULL) {
        erreur("memoire insuffisante");
    }
    c->age = age;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            c->compteurs[i][j] = 0;
        }
    }
    c->suivant = NULL;
    return c;
}

/* Insere un nouvel age au bon endroit pour que la liste reste triee.
   Renvoie la tete de la liste (l'age ne doit pas deja etre dans la liste). */
ChainonAge *insererAge(ChainonAge *pliste, int age)
{
    ChainonAge *nouveau = creationChainonAge(age);
    ChainonAge *p1;

    /* Liste vide, ou age plus petit que le premier : insertion en debut */
    if (pliste == NULL || age < pliste->age) {
        nouveau->suivant = pliste;
        return nouveau;
    }

    /* Sinon on avance tant que le chainon suivant a un age plus petit */
    p1 = pliste;
    while (p1->suivant != NULL && p1->suivant->age < age) {
        p1 = p1->suivant;
    }
    nouveau->suivant = p1->suivant;
    p1->suivant = nouveau;
    return pliste;
}

/* Renvoie le chainon de cet age, ou NULL s'il n'existe pas */
ChainonAge *chercherAge(ChainonAge *pliste, int age)
{
    ChainonAge *p1 = pliste;

    while (p1 != NULL && p1->age < age) {
        p1 = p1->suivant;
    }
    if (p1 != NULL && p1->age == age) {
        return p1;
    }
    return NULL;
}

/* On libere chaque chainon un par un */
void libererListe(ChainonAge *pliste)
{
    ChainonAge *p1;

    while (pliste != NULL) {
        p1 = pliste;
        pliste = pliste->suivant;
        free(p1);
    }
}

/* ---------- Affichage ---------- */

/* Affiche 'longueur' fois le caractere c */
void afficherRepetition(char c, int longueur)
{
    int i;

    for (i = 0; i < longueur; i++) {
        printf("%c", c);
    }
}

/* Longueur d'une barre proportionnelle a valeur / valeurMax (au moins 1 si valeur > 0) */
int longueurBarre(unsigned int valeur, unsigned int valeurMax, int largeur)
{
    int longueur;

    if (valeur == 0 || valeurMax == 0) {
        return 0;
    }
    longueur = (valeur * largeur) / valeurMax;
    if (longueur < 1) {
        longueur = 1;
    }
    return longueur;
}

/* Ecrit l'intitule de la tranche : "42" ou "40-44" */
void ecrireIntitule(char *intitule, int tranche, int tailleTranche)
{
    if (tailleTranche == 1) {
        sprintf(intitule, "%d", tranche);
    } else {
        sprintf(intitule, "%d-%d", tranche * tailleTranche, tranche * tailleTranche + tailleTranche - 1);
    }
}

/* Remplit valeurs[tranche][colonne] en appliquant les filtres.
   Mode genre : colonne 0 = hommes, colonne 1 = femmes.
   Mode type  : colonne 0 = conducteurs, 1 = passagers, 2 = pietons.
   Renvoie le total de personnes comptees. Les personnes dont le genre (ou le type)
   est inconnu sont ajoutees a *ignores. */
unsigned long remplirValeurs(ChainonAge *pliste, Vue *vue,
                             unsigned int valeurs[][3], unsigned long *ignores)
{
    ChainonAge *p1 = pliste;
    unsigned long total = 0;
    unsigned int nombre;
    int tranche, type, genre;

    while (p1 != NULL) {
        tranche = p1->age / vue->tailleTranche;

        for (type = 0; type < 4; type++) {
            for (genre = 0; genre < 3; genre++) {
                if ((vue->filtreType == 0 || vue->filtreType == type) &&
                    (vue->filtreGenre == 0 || vue->filtreGenre == genre)) {
                    nombre = p1->compteurs[type][genre];

                    if (vue->parGenre == 1) {
                        if (genre == GENRE_INCONNU) {
                            *ignores += nombre;
                        } else {
                            valeurs[tranche][genre - 1] += nombre;
                            total += nombre;
                        }
                    } else {
                        if (type == USAGER_INCONNUE) {
                            *ignores += nombre;
                        } else {
                            valeurs[tranche][type - 1] += nombre;
                            total += nombre;
                        }
                    }
                }
            }
        }
        p1 = p1->suivant;
    }
    return total;
}

/* Pyramide : hommes a gauche, femmes a droite */
void afficherParGenre(unsigned int valeurs[][3], int derniereTranche,
                      int tailleTranche, unsigned long total)
{
    unsigned int valeurMax = 0;
    int tranche, gauche, droite;
    char intitule[16];

    /* La plus grande valeur sert a calculer la longueur des barres */
    for (tranche = 0; tranche <= derniereTranche; tranche++) {
        if (valeurs[tranche][0] > valeurMax) {
            valeurMax = valeurs[tranche][0];
        }
        if (valeurs[tranche][1] > valeurMax) {
            valeurMax = valeurs[tranche][1];
        }
    }

    printf("  %-7s %7s ", "Age", "Hommes");
    afficherRepetition(' ', LARGEUR_BARRE);
    printf("|");
    afficherRepetition(' ', LARGEUR_BARRE);
    printf(" %s\n", "Femmes");

    for (tranche = 0; tranche <= derniereTranche; tranche++) {
        if (valeurs[tranche][0] + valeurs[tranche][1] > 0) {
            ecrireIntitule(intitule, tranche, tailleTranche);
            gauche = longueurBarre(valeurs[tranche][0], valeurMax, LARGEUR_BARRE);
            droite = longueurBarre(valeurs[tranche][1], valeurMax, LARGEUR_BARRE);

            printf("  %-7s %6.2f%% ", intitule, 100.0 * valeurs[tranche][0] / total);
            afficherRepetition(' ', LARGEUR_BARRE - gauche);
            afficherRepetition('#', gauche);
            printf("|");
            afficherRepetition('#', droite);
            afficherRepetition(' ', LARGEUR_BARRE - droite);
            printf(" %6.2f%%\n", 100.0 * valeurs[tranche][1] / total);
        }
    }
}

/* Repartition par type : un pourcentage par type et une barre pour le total */
void afficherParType(unsigned int valeurs[][3], int derniereTranche,
                     int tailleTranche, unsigned long total)
{
    unsigned int valeurMax = 0, somme;
    int tranche;
    char intitule[16];

    for (tranche = 0; tranche <= derniereTranche; tranche++) {
        somme = valeurs[tranche][0] + valeurs[tranche][1] + valeurs[tranche][2];
        if (somme > valeurMax) {
            valeurMax = somme;
        }
    }

    printf("  %-7s %11s %9s %8s %8s\n", "Age", "Conducteurs", "Passagers", "Pietons", "Total");
    for (tranche = 0; tranche <= derniereTranche; tranche++) {
        somme = valeurs[tranche][0] + valeurs[tranche][1] + valeurs[tranche][2];
        if (somme > 0) {
            ecrireIntitule(intitule, tranche, tailleTranche);
            printf("  %-7s %10.2f%% %8.2f%% %7.2f%% %7.2f%% ", intitule,
                   100.0 * valeurs[tranche][0] / total,
                   100.0 * valeurs[tranche][1] / total,
                   100.0 * valeurs[tranche][2] / total,
                   100.0 * somme / total);
            afficherRepetition('#', longueurBarre(somme, valeurMax, LARGEUR_BARRE));
            printf("\n");
        }
    }
}

void afficherPyramide(ChainonAge *pliste, Vue *vue, unsigned long ageInconnu)
{
    unsigned int valeurs[NB_TRANCHES_MAX][3] = {0};
    unsigned long total, ignores = 0;
    ChainonAge *dernier;
    int derniereTranche;

    total = remplirValeurs(pliste, vue, valeurs, &ignores);

    if (vue->parGenre == 1) {
        afficherTitre("PYRAMIDE DES AGES (genre)");
    } else {
        afficherTitre("REPARTITION DES AGES (type)");
    }
    if (total == 0) {
        printf("  Aucune donnee pour ces filtres.\n");
        return;
    }

    /* La liste est triee : le dernier chainon a l'age le plus grand */
    dernier = pliste;
    while (dernier->suivant != NULL) {
        dernier = dernier->suivant;
    }
    derniereTranche = dernier->age / vue->tailleTranche;

    if (vue->parGenre == 1) {
        afficherParGenre(valeurs, derniereTranche, vue->tailleTranche, total);
    } else {
        afficherParType(valeurs, derniereTranche, vue->tailleTranche, total);
    }

    printf("\n  Pourcentages calcules sur %lu personnes affichees.\n", total);
    if (ignores > 0 || ageInconnu > 0) {
        if (vue->parGenre == 1) {
            printf("  Non pris en compte : %lu (genre inconnu), %lu (age inconnu).\n", ignores, ageInconnu);
        } else {
            printf("  Non pris en compte : %lu (type inconnu), %lu (age inconnu).\n", ignores, ageInconnu);
        }
    }
}

/* ---------- Mode AGE_DATA ---------- */

void modeAgeData(char *chemin)
{
    ChainonAge *pliste = NULL;          /* debut de la liste chainee */
    ChainonAge *c;
    unsigned long ageInconnu = 0;       /* victimes dont l'age est inconnu */
    Vue vue = {1, 0, 0, 1};             /* par genre, sans filtre, tranches de 1 an */
    FILE *fichier;
    Ligne l;
    int age;
    long choix, reponse;
    int quitter = 0;

    printf("Chargement de \"%s\" ...\n", chemin);
    fichier = ouvrirCsv(chemin);
    while (lireLigne(fichier, &l)) {
        age = calculerAge(l.annee, l.anneeNaissance);
        if (age == AGE_INCONNU) {
            ageInconnu++;
        } else {
            c = chercherAge(pliste, age);
            if (c == NULL) {
                pliste = insererAge(pliste, age);
                c = chercherAge(pliste, age);
            }
            c->compteurs[l.typeUsager][l.genre]++;
        }
    }
    fclose(fichier);
    printf("Chargement termine.\n");

    while (quitter == 0) {
        afficherTitre("STATISTIQUES PAR AGE");
        printf("  Reglages : affichage = ");
        if (vue.parGenre == 1) {
            printf("genre");
        } else {
            printf("type");
        }
        printf(" | type = ");
        if (vue.filtreType == 0) {
            printf("tous");
        } else {
            printf("%s", libelleUsager(vue.filtreType));
        }
        printf(" | genre = ");
        if (vue.filtreGenre == 0) {
            printf("tous");
        } else {
            printf("%s", libelleGenre(vue.filtreGenre));
        }
        printf(" | tranche = %d an(s)\n\n", vue.tailleTranche);
        printf("  1) Afficher la pyramide\n");
        printf("  2) Repartition par genre ou par type\n");
        printf("  3) Filtrer par type de personne\n");
        printf("  4) Filtrer par genre\n");
        printf("  5) Changer la taille des tranches d'age\n");
        printf("  0) Quitter\n\n");

        if (lireNombre("Votre choix : ", 0, 5, &choix) == SAISIE_QUITTER || choix == 0) {
            quitter = 1;
        } else if (choix == 1) {
            if (pliste == NULL) {
                printf("\n  Aucune donnee avec un age connu.\n");
            } else {
                afficherPyramide(pliste, &vue, ageInconnu);
            }
        } else if (choix == 2) {
            if (lireNombre("  1 = par genre, 2 = par type : ", 1, 2, &reponse) == SAISIE_QUITTER) {
                quitter = 1;
            } else if (reponse == 1) {
                vue.parGenre = 1;
            } else {
                vue.parGenre = 0;
            }
        } else if (choix == 3) {
            if (lireNombre("  0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons : ",
                           0, 3, &reponse) == SAISIE_QUITTER) {
                quitter = 1;
            } else {
                vue.filtreType = reponse;
            }
        } else if (choix == 4) {
            if (lireNombre("  0 = tous, 1 = hommes, 2 = femmes : ", 0, 2, &reponse) == SAISIE_QUITTER) {
                quitter = 1;
            } else {
                vue.filtreGenre = reponse;
            }
        } else if (choix == 5) {
            if (lireNombre("  1 = 1 an, 2 = 5 ans, 3 = 10 ans : ", 1, 3, &reponse) == SAISIE_QUITTER) {
                quitter = 1;
            } else if (reponse == 1) {
                vue.tailleTranche = 1;
            } else if (reponse == 2) {
                vue.tailleTranche = 5;
            } else {
                vue.tailleTranche = 10;
            }
        }
    }

    libererListe(pliste);
    printf("\nAu revoir !\n");
}
