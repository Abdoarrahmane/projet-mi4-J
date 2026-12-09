#include <stdlib.h>
#include <string.h>
#include "crash_avl.h"

long long creerCle(int annee, int idCollision)
{
    return (long long)annee * 100000000LL + idCollision;
}


int minimum(int a, int b)
{
    if (a < b) {
        return a;
    }
    return b;
}

int maximum(int a, int b)
{
    if (a > b) {
        return a;
    }
    return b;
}

Arbre *creerArbre(long long e)
{
    Arbre *noeud = malloc(sizeof(Arbre));

    if (noeud == NULL) {
        erreur("memoire insuffisante");
    }
    noeud->elmt = e;
    noeud->vehicules = NULL;
    noeud->fg = NULL;           
    noeud->fd = NULL;
    noeud->equilibre = 0;       
    return noeud;
}

Arbre *recherche(Arbre *a, long long e)
{
    if (a == NULL) {
        return NULL;
    }
    if (a->elmt == e) {
        return a;
    }
    if (e < a->elmt) {
        return recherche(a->fg, e);
    }
    return recherche(a->fd, e);
}

Arbre *rotationGauche(Arbre *a)
{
    Arbre *pivot;
    int eq_a, eq_p;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - maximum(eq_p, 0) - 1;
    pivot->equilibre = minimum(minimum(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

    a = pivot;
    return a;
}

Arbre *rotationDroite(Arbre *a)
{
    Arbre *pivot;
    int eq_a, eq_p;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - minimum(eq_p, 0) + 1;
    pivot->equilibre = maximum(maximum(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);

    a = pivot;
    return a;
}

Arbre *doubleRotationGauche(Arbre *a)
{
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

Arbre *doubleRotationDroite(Arbre *a)
{
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

Arbre *equilibrerAVL(Arbre *a)
{
    if (a->equilibre >= 2) {                    
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }
        return doubleRotationGauche(a);
    }
    if (a->equilibre <= -2) {                  
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }
        return doubleRotationDroite(a);
    }
    return a;
}


Arbre *insertionAVL(Arbre *a, long long e, int *h)
{
    if (a == NULL) {
        *h = 1;                                
        return creerArbre(e);
    } else if (e < a->elmt) {
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;                              
    } else if (e > a->elmt) {
        a->fd = insertionAVL(a->fd, e, h);
    } else {
        *h = 0;                                
        return a;
    }

    if (*h != 0) {                              
        a->equilibre = a->equilibre + *h;       
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {                
            *h = 0;                             
        } else {
            *h = 1;
        }
    }
    return a;
}


Vehicule *creationVehicule(char *idVehicule)
{
    Vehicule *v = malloc(sizeof(Vehicule));

    if (v == NULL) {
        erreur("memoire insuffisante");
    }
    strcpy(v->id, idVehicule);
    v->trajet = 0;
    v->victimes = NULL;
    v->suivant = NULL;
    return v;
}

Vehicule *obtenirVehicule(Arbre *accident, char *idVehicule)
{
    Vehicule *p1;
    Vehicule *nouveau;

    if (accident->vehicules == NULL) {
        accident->vehicules = creationVehicule(idVehicule);
        return accident->vehicules;
    }

    p1 = accident->vehicules;
    while (1) {
        if (strcmp(p1->id, idVehicule) == 0) {
            return p1;
        }
        if (p1->suivant == NULL) {
            break;
        }
        p1 = p1->suivant;
    }

    nouveau = creationVehicule(idVehicule);
    p1->suivant = nouveau;
    return nouveau;
}

void ajouterVictime(Vehicule *v, int age, int typeUsager, int genre, int gravite)
{
    Victime *nouveau;
    Victime *p1;

    nouveau = malloc(sizeof(Victime));
    if (nouveau == NULL) {
        erreur("memoire insuffisante");
    }
    nouveau->age = age;
    nouveau->typeUsager = typeUsager;
    nouveau->genre = genre;
    nouveau->gravite = gravite;
    nouveau->suivant = NULL;

    if (v->victimes == NULL) {
        v->victimes = nouveau;              
        return;
    }
    p1 = v->victimes;
    while (p1->suivant != NULL) {           
        p1 = p1->suivant;
    }
    p1->suivant = nouveau;
}


void libererVictimes(Victime *liste)
{
    Victime *p1;

    while (liste != NULL) {
        p1 = liste;
        liste = liste->suivant;
        free(p1);
    }
}

void libererVehicules(Vehicule *liste)
{
    Vehicule *p1;

    while (liste != NULL) {
        p1 = liste;
        liste = liste->suivant;
        libererVictimes(p1->victimes);
        free(p1);
    }
}

void libererArbre(Arbre *a)
{
    if (a == NULL) {
        return;
    }
    libererArbre(a->fg);
    libererArbre(a->fd);
    libererVehicules(a->vehicules);
    free(a);
}
