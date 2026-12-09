#include <stdio.h>
#include "crash_data.h"
#include "crash_avl.h"
#include "csv_reader.h"
#include "common.h"
#include "ui.h"

/* Affiche le recapitulatif d'un accident : vehicules puis victimes de chaque vehicule */
void afficherAccident(Arbre *accident)
{
    Vehicule *v;
    Victime *victime;
    char titre[64];
    unsigned long nbVehicules = 0, nbVictimes = 0;
    int annee = (int)(accident->elmt / 100000000LL);
    int id = (int)(accident->elmt % 100000000LL);

    /* On compte d'abord les vehicules et les victimes */
    for (v = accident->vehicules; v != NULL; v = v->suivant) {
        nbVehicules++;
        for (victime = v->victimes; victime != NULL; victime = victime->suivant) {
            nbVictimes++;
        }
    }

    sprintf(titre, "ACCIDENT %d%08d", annee, id);
    afficherTitre(titre);
    printf("  Vehicules impliques : %lu    Victimes : %lu\n", nbVehicules, nbVictimes);

    for (v = accident->vehicules; v != NULL; v = v->suivant) {
        printf("\n  Vehicule %s - Trajet : %s\n", v->id, libelleTrajet(v->trajet));
        printf("  ----------------------------------------------------\n");
        for (victime = v->victimes; victime != NULL; victime = victime->suivant) {
            printf("    - %-14s | %-16s | ", libelleUsager(victime->typeUsager),
                   libelleGenre(victime->genre));
            if (victime->age == AGE_INCONNU) {
                printf("age inconnu | ");
            } else {
                printf("%3d ans      | ", victime->age);
            }
            printf("%s\n", libelleGravite(victime->gravite));
        }
    }
}

void modeCrashData(char *chemin)
{
    Arbre *racine = NULL;           /* racine de l'AVL */
    Arbre *accident;
    Vehicule *v;
    FILE *fichier;
    Ligne l;
    long long cle;
    int h;                          /* variation de hauteur, demandee par insertionAVL */
    unsigned long nbAccidents = 0;
    long annee, id;

    printf("Chargement de \"%s\" (cela peut prendre quelques secondes) ...\n", chemin);
    fichier = ouvrirCsv(chemin);
    while (lireLigne(fichier, &l)) {
        /* 1) On cherche l'accident dans l'AVL, on l'insere s'il n'y est pas encore */
        cle = creerCle(l.annee, l.idCollision);
        accident = recherche(racine, cle);
        if (accident == NULL) {
            racine = insertionAVL(racine, cle, &h);
            accident = recherche(racine, cle);
            nbAccidents++;
        }

        /* 2) On recupere le vehicule dans la liste de l'accident (cree s'il n'existe pas) */
        v = obtenirVehicule(accident, l.idVehicule);

        /* Le trajet est donne sur chaque ligne : on garde celui du conducteur en priorite */
        if (l.trajet != 0 && (v->trajet == 0 || l.typeUsager == USAGER_CONDUCTEUR)) {
            v->trajet = l.trajet;
        }

        /* 3) On ajoute la victime a la liste du vehicule */
        ajouterVictime(v, calculerAge(l.annee, l.anneeNaissance), l.typeUsager, l.genre, l.gravite);
    }
    fclose(fichier);
    printf("Chargement termine : %lu accidents en memoire.\n", nbAccidents);

    while (1) {
        afficherTitre("RECHERCHE D'UN ACCIDENT");
        if (lireNombre("Annee de l'accident (2005-2024, q pour quitter) : ",
                       ANNEE_MIN, ANNEE_MAX, &annee) == SAISIE_QUITTER) {
            break;
        }
        if (lireNombre("Identifiant de l'accident (collision_id) : ",
                       0, ID_COLLISION_MAX, &id) == SAISIE_QUITTER) {
            break;
        }
        accident = recherche(racine, creerCle((int)annee, (int)id));
        if (accident == NULL) {
            printf("\n  Aucun accident ne correspond a la recherche (annee %ld, id %ld).\n", annee, id);
        } else {
            afficherAccident(accident);
        }
    }

    libererArbre(racine);
    printf("\nAu revoir !\n");
}
