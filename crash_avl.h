#ifndef CRASH_AVL_H
#define CRASH_AVL_H

#include "common.h"

/* Chainon de la liste des victimes d'un vehicule */
typedef struct victime {
    unsigned char age;
    unsigned char typeUsager;
    unsigned char genre;
    unsigned char gravite;
    struct victime *suivant;
} Victime;

/* Chainon de la liste des vehicules d'un accident */
typedef struct vehicule {
    char id[TAILLE_ID_VEHICULE];
    unsigned char trajet;
    Victime *victimes;              /* tete de la liste des victimes */
    struct vehicule *suivant;
} Vehicule;

/* Noeud de l'AVL = un accident.
   elmt = cle de l'accident : annee * 100 000 000 + collision_id (ex : 200500000001) */
typedef struct arbre {
    long long elmt;
    Vehicule *vehicules;            /* tete de la liste des vehicules */
    struct arbre *fg;
    struct arbre *fd;
    int equilibre;                  /* hauteur sous-arbre droit - hauteur sous-arbre gauche */
} Arbre;

/* Calcule la cle d'un accident a partir de son annee et de son collision_id */
long long creerCle(int annee, int idCollision);

/* Fonctions de l'AVL (vues en cours) */
Arbre *creerArbre(long long e);
Arbre *recherche(Arbre *a, long long e);
Arbre *insertionAVL(Arbre *a, long long e, int *h);

/* Liste des vehicules et des victimes d'un accident */
Vehicule *obtenirVehicule(Arbre *accident, char *idVehicule);
void ajouterVictime(Vehicule *v, int age, int typeUsager, int genre, int gravite);

/* Libere tout l'arbre (accidents, vehicules et victimes) */
void libererArbre(Arbre *a);

#endif
