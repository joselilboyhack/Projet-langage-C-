#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "instance.h"

int lire_instance(const char *nom, TypeDistance type, Instance *instance)
{
    char ligne[256];
    int i, num, section = 0;
    FILE *f;

    instance->n = 0;
    instance->x = NULL;
    instance->y = NULL;
    instance->type = type;

    f = fopen(nom, "r");
    if (f == NULL) {
        perror(nom);
        return -1;
    }

    /* en-tete */
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        if (strncmp(ligne, "DIMENSION", 9) == 0) {
            char *p = strchr(ligne, ':');
            if (p != NULL)
                instance->n = atoi(p + 1);
        } else if (strncmp(ligne, "NODE_COORD_SECTION", 18) == 0) {
            section = 1;
            break;
        }
    }
    if (!section || instance->n <= 0) {
        fprintf(stderr, "Erreur : en-tete invalide dans %s\n", nom);
        fclose(f);
        return -1;
    }

    instance->x = malloc(instance->n * sizeof *instance->x);
    instance->y = malloc(instance->n * sizeof *instance->y);
    if (instance->x == NULL || instance->y == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        fclose(f);
        instance_liberer(instance);
        return -1;
    }

    /* coordonnees */
    for (i = 0; i < instance->n; i++) {
        if (fscanf(f, "%d %lf %lf", &num, &instance->x[i], &instance->y[i]) != 3
            || num != i + 1) {
            fprintf(stderr, "Erreur : ville %d illisible dans %s\n", i + 1, nom);
            fclose(f);
            instance_liberer(instance);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

double distance_instance(const Instance *instance, int i, int j)
{
    double dx = instance->x[i] - instance->x[j];
    double dy = instance->y[i] - instance->y[j];

    switch (instance->type) {
    case DIST_MANHATTAN:
        return fabs(dx) + fabs(dy);
    case DIST_ARRONDIE:
        return floor(sqrt(dx * dx + dy * dy) + 0.5);
    default: /* DIST_EUCLIDIENNE */
        return sqrt(dx * dx + dy * dy);
    }
}

void liberer_instance(Instance *instance)
{
    free(instance->x);
    free(instance->y);
    instance->x = NULL;
    instance->y = NULL;
    instance->n = 0;
}