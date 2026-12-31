#ifndef PARCOURS_H
#define PARCOURS_H

#include "instance.h"

typedef struct {
    int n;        /* nombre de villes */
    int *ville;   /* ville[i] : ville en position i */
    int *pos;     /* pos[vs] : position de la ville vs */
} Parcours;

int creer_parcours(Parcours *t, const int *villes, int n);
double longueur_parcours(const Instance *instance, const Parcours *p);
void liberer_parcours(Parcours *t);

#endif