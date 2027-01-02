#ifndef SOLVEUR_H
#define SOLVEUR_H

#include "parcours.h"
#include "instance.h"
#include "mouvement.h"

typedef struct {
    long nb_mouvements; // pour connaitre le nombre de mouvement donc combien de fois trouve = 1 
    double temps;                
    double longueur;
} stats_du_resol;

int solveur_recherche_locale(Parcours *t, const Instance *inst,
                             fct_mouvement mvt, stats_du_resol *stats); // c'est la beaute de la comprenhension de pointeur modifier directement et traivailler sur une copie

#endif
