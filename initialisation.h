#ifndef INITIALISATION_H
#define INITIALISATION_H

#include "instance.h"

int initialisation_aleatoire(const Instance *instance, unsigned int graine, int *ville);
int initialisation_plus_proche_voisin(const Instance *instance, int depart, int *ville);

#endif
