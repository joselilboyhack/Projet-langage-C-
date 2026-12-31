#ifndef MOUVEMENT_H
#define MOUVEMENT_H

#include "tournee.h"  
#include "instance.h" // ici on aura besoin pour le coordonnée 

typedef int (*fct_mouvement)(tournee *t, const instance *inst);

int mouvement_2opt(tournee *t, const instance *inst);  // juste le prototype 
int mouvement_oropt(tournee *t, const instance *inst);

#endif