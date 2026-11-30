/* tournee.h : une tournee = une permutation des villes */
#ifndef TOURNEE_H
#define TOURNEE_H

#include "instance.h"

typedef struct {
    int n;          /* nombre de villes */
    int *ville;     /* ville[k] = k-ieme ville visitee */
    int *pos;       /* pos[v] = position de la ville v dans ville[] (evite de chercher en O(n)) */
    double longueur; /* longueur courante de la tournee */
} tournee;

/* construit une tournee a partir d'un ordre de visite (copie ordre).
   verifie que ordre est bien une permutation de 0..n-1.
   renvoie 0 si OK, -1 sinon (message sur stderr). */
int tournee_creer(tournee *t, const instance *inst, const int *ordre);

/* recalcule la longueur de la tournee depuis zero (L de l'enonce) */
double tournee_calculer_longueur(const instance *inst, const tournee *t);

/* libere la memoire de t */
void tournee_liberer(tournee *t);

#endif
