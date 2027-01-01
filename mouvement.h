#ifndef MOUVEMENT_H
#define MOUVEMENT_H

#include "parcours.h"  
#include "instance.h" // ici on aura besoin pour le coordonnée 

typedef int (*fct_mouvement)(Parcours *t, const Instance *inst); 

int mouvement_2opt(Parcours *t, const Instance *inst);  // juste le prototype 
int mouvement_oropt(Parcours *t, const Instance *inst);

#endif