#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instance.h"
#include "parcours.h"
#include "initialisation.h"
//#include "mouvement.h"
//#include "solveur.h"

static void usage(const char *prog)  
{
    fprintf(stderr,                   // sortie des erreurs
        "Usage : %s <fichier.tsp> <distance> <construction> <mouvement> [parcours]\n"
        "  distance     : euclidienne | arrondie | manhattan\n"
        "  construction : aleatoire | plusprochevoisin \n"
        "  mouvement    : 2opt | oropt\n", prog);   // prog remplace %s
}



int main(int argc, char **argv)
{
    Instance instance;
    Parcours p;
    //Resultat res;
    TypeDistance distance;
    //fct_mouvement mouvement;
    int *ville;
    int sol_initiale, code = EXIT_FAILURE;

    if (argc < 5) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[2], "euclidienne") == 0)
        distance = DIST_EUCLIDIENNE;
    else if (strcmp(argv[2], "arrondie") == 0)
        distance = DIST_ARRONDIE;
    else if (strcmp(argv[2], "manhattan") == 0)
        distance = DIST_MANHATTAN;
    else {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    /**if (strcmp(argv[4], "2opt") == 0)
        mouvement = mouvement_2opt;
    else if (strcmp(argv[4], "oropt") == 0)
        mouvement = mouvement_oropt;
    else {
        usage(argv[0]);
        return EXIT_FAILURE;
    }*/

    if (lire_instance(argv[1], distance, &instance) != 0)
        return EXIT_FAILURE;

    ville = malloc(instance.n * sizeof *ville);
    if (ville == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante\n");
        liberer_instance(&instance);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[3], "aleatoire") == 0)
        sol_initiale = initialisation_aleatoire(&instance, 42, ville);
    else if (strcmp(argv[3], "plusprochevoisin") == 0)
        sol_initiale = initialisation_plus_proche_voisin(&instance, 0, ville);
    else {
        usage(argv[0]);
        sol_initiale = -1;
    }

    /**if (sol_initiale == 0 && creer_parcours(&p, ville, instance.n) == 0) {
        printf("Villes : %d\n", instance.n);
        printf("Longueur initiale : %.2f\n", longueur_parcours(&instance, &p));
        if (solveur_resoudre(&instance, &p, mouvement, &res) == 0) {
            printf("Longueur finale   : %.2f\n", res.longueur);
            printf("Mouvements        : %ld\n", res.nb_mouvements);
            printf("Temps (s)         : %.3f\n", res.temps);
            code = EXIT_SUCCESS;
        } else {
            fprintf(stderr, "Erreur : echec du solveur\n");
        }
        liberer_parcours(&p);
    }*/

    free(ville);
    liberer_instance(&instance);
    return code;
}