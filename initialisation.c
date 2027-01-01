#include <stdio.h>
#include <stdlib.h>
#include "initialisation.h"

int initialisation_aleatoire(const Instance *instance, unsigned int graine, int *ville)
{
    int i, j, tmp;

    for (i = 0; i < instance->n; i++)
        ville[i] = i;

    
    srand(graine);
    for (i = instance->n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = ville[i];
        ville[i] = ville[j];
        ville[j] = tmp;
    }
    return 0;
}

int initialisation_plus_proche_voisin(const Instance *instance, int depart, int *ville)
{
    int i, j, meilleur, tmp;
    double d, dmin;

    if (depart < 0 || depart >= instance->n) {
        fprintf(stderr, "Erreur : ville de depart invalide\n");
        return -1;
    }
    for (i = 0; i < instance->n; i++)
        ville[i] = i;
    ville[0] = depart;
    ville[depart] = 0;

    /* ville[0..i-1] : deja visitees ; ville[i..n-1] : restantes */
    for (i = 1; i < instance->n; i++) {
        meilleur = i;
        dmin = distance_instance(instance, ville[i - 1], ville[i]);
        for (j = i + 1; j < instance->n; j++) {
            d = distance_instance(instance, ville[i - 1], ville[j]);
            if (d < dmin) {
                dmin = d;
                meilleur = j;
            }
        }
        tmp = ville[i];
        ville[i] = ville[meilleur];
        ville[meilleur] = tmp;
    }
    return 0;
}