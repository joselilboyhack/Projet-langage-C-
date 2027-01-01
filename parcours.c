
#include <stdio.h>
#include <stdlib.h>
#include "parcours.h"

/**stocker un parcours des villes et vérifir s'il est valide ou pas et calculer sa longueur.*/

int creer_parcours(Parcours *t, const int *villes, int n)
{
    int i, v;

    t->n = n;
    t->ville = malloc(n * sizeof *t->ville);
    t->pos = malloc(n * sizeof *t->pos);
    if (t->ville == NULL || t->pos == NULL) {
        fprintf(stderr, "Erreur : allocation de la tournee impossible\n");
        liberer_parcours(t);
        return -1;
    }
    for (i = 0; i < n; i++)
        t->pos[i] = -1;              /* -1 c'est à dire ville pas encore visitée */

    for (i = 0; i < n; i++) {
        v = villes[i];
        if (v < 0 || v >= n || t->pos[v] != -1) {
            fprintf(stderr, "Erreur : ville %d invalide ou repetee\n", v);
            liberer_parcours(t);
            return -1;
        }
        t->ville[i] = v;
        t->pos[v] = i;
    }
    return 0;
}

double longueur_parcours(const Instance *instance, const Parcours *p)
{
    double total = 0.0;
    int i;

    for (i = 0; i < p->n; i++)
        total += distance_instance(instance, p->ville[i], p->ville[(i + 1) % p->n]);
    return total;
}

void liberer_parcours(Parcours *t)
{
    free(t->ville);
    free(t->pos);
    t->ville = NULL;
    t->pos = NULL;
    t->n = 0;
}