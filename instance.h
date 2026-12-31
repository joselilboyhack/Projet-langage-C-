#ifndef INSTANCE_H       
#define INSTANCE_H

#define DIST_EUCLIDIENNE 0
#define DIST_ARRONDIE    1
#define DIST_MANHATTAN   2

typedef int TypeDistance;

typedef struct {
    int n;                  // nombre de villes
    double *x, *y;          // tableaux des coordonnées
    TypeDistance type;      // type de distance choisie
} Instance;

int lire_instance(const char *nom, TypeDistance type, Instance *instance);
double distance_instance(const Instance *instance, int i, int j);
void liberer_instance(Instance *instance);

#endif