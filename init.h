/* init.h : constructions de la solution initiale */
#ifndef INIT_H
#define INIT_H

#include "instance.h"

/* Chaque fonction remplit ordre (tableau de inst->n entiers deja alloue
   par l'appelant) avec une permutation de 0..n-1.
   Renvoient 0 si OK, -1 en cas d'echec. */

/* ordre aleatoire (melange de Fisher-Yates) */
int init_aleatoire(const instance *inst, int *ordre, unsigned int graine);

/* plus proche voisin : on part de la ville 0, puis on va toujours
   vers la ville non visitee la plus proche */
int init_plus_proche_voisin(const instance *inst, int *ordre);

#endif
