#include <stdlib.h>
#include <string.h>
#include "crash_avl.h"

long long creerCle(int annee, int idCollision)
{
    return (long long)annee * 100000000LL + idCollision;
}

/* ---------- Petites fonctions utiles pour les formules de rotation ---------- */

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

/* ---------- AVL : fonctions vues en cours ---------- */

/* Cree un noeud (un accident) sans fils et sans vehicule */
Arbre *creerArbre(long long e)
{
    Arbre *noeud = malloc(sizeof(Arbre));

    if (noeud == NULL) {
        erreur("memoire insuffisante");
    }
    noeud->elmt = e;
    noeud->vehicules = NULL;
    noeud->fg = NULL;           /* le noeud n'a pas de fils a sa creation */
    noeud->fd = NULL;
    noeud->equilibre = 0;       /* donc son equilibre est 0 */
    return noeud;
}

/* Recherche d'un ABR : on va a gauche si e est plus petit, a droite sinon */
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

/* Rotation simple a gauche (le fils droit devient la racine) */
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

/* Rotation simple a droite (le fils gauche devient la racine) */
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

/* Choisit la bonne rotation selon l'equilibre de la racine et de son fils */
Arbre *equilibrerAVL(Arbre *a)
{
    if (a->equilibre >= 2) {                    /* sous-arbre droit trop profond */
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }
        return doubleRotationGauche(a);
    }
    if (a->equilibre <= -2) {                   /* sous-arbre gauche trop profond */
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }
        return doubleRotationDroite(a);
    }
    return a;
}

/* Insertion dans l'AVL. h = variation de hauteur du sous-arbre apres l'insertion.
   Si e existe deja, l'arbre n'est pas modifie. */
Arbre *insertionAVL(Arbre *a, long long e, int *h)
{
    if (a == NULL) {
        *h = 1;                                 /* on ajoute un element : l'equilibre va changer */
        return creerArbre(e);
    } else if (e < a->elmt) {
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;                               /* difference de -1 si on insere a gauche */
    } else if (e > a->elmt) {
        a->fd = insertionAVL(a->fd, e, h);
    } else {
        *h = 0;                                 /* deja dans l'arbre : pas de changement */
        return a;
    }

    if (*h != 0) {                              /* s'il y a un changement... */
        a->equilibre = a->equilibre + *h;       /* ...mise a jour du facteur d'equilibre */
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {                /* si l'arbre est equilibre a nouveau... */
            *h = 0;                             /* ...ses ancetres ne changent pas */
        } else {
            *h = 1;
        }
    }
    return a;
}

/* ---------- Liste des vehicules et liste des victimes (listes chainees) ---------- */

/* Cree un chainon vehicule (sans victime) */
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

/* Renvoie le vehicule de l'accident ayant cet identifiant.
   S'il n'existe pas encore, on le cree et on l'ajoute en fin de liste (insertFin). */
Vehicule *obtenirVehicule(Arbre *accident, char *idVehicule)
{
    Vehicule *p1;
    Vehicule *nouveau;

    /* Liste vide : le nouveau vehicule est le premier */
    if (accident->vehicules == NULL) {
        accident->vehicules = creationVehicule(idVehicule);
        return accident->vehicules;
    }

    /* On parcourt la liste : si le vehicule y est deja, on le renvoie.
       On s'arrete sur le dernier chainon. */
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

    /* Pas trouve : on cree le vehicule et on le met apres le dernier chainon */
    nouveau = creationVehicule(idVehicule);
    p1->suivant = nouveau;
    return nouveau;
}

/* Ajoute une victime a la fin de la liste du vehicule (insertFin) */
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
        v->victimes = nouveau;              /* premiere victime du vehicule */
        return;
    }
    p1 = v->victimes;
    while (p1->suivant != NULL) {           /* on va jusqu'au dernier chainon */
        p1 = p1->suivant;
    }
    p1->suivant = nouveau;
}

/* ---------- Liberation de la memoire ---------- */

/* On libere chaque chainon un par un (comme suppDebut) */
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

/* On libere les deux fils puis le noeud lui-meme */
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
