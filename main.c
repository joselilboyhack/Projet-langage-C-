
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instance.h"
#include "tournee.h"
#include "init.h"

static void afficher_usage(const char *programme) {
    fprintf(stderr, "usage : %s fichier.tsp [euc|arr|manh] [ppv|alea] [graine]\n", programme);
}

static int lire_distance(const char *texte, type_distance *type) {
    if (strcmp(texte, "euc") == 0)
        *type = DIST_EUCLIDIENNE;
    else if (strcmp(texte, "arr") == 0)
        *type = DIST_EUCLIDIENNE_ARRONDIE;
    else if (strcmp(texte, "manh") == 0)
        *type = DIST_MANHATTAN;
    else {
        fprintf(stderr, "distance inconnue : %s\n", texte);
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    instance inst;
    tournee t;
    type_distance type = DIST_EUCLIDIENNE_ARRONDIE;
    const char *construction = "ppv";
    unsigned int graine = 1;
    int *ordre;
    int code;

    if (argc < 2 || argc > 5) {
        afficher_usage(argv[0]);
        return 1;
    }
    if (argc >= 3 && lire_distance(argv[2], &type) != 0)
        return 1;
    if (argc >= 4)
        construction = argv[3];
    if (argc >= 5)
        graine = (unsigned int)strtoul(argv[4], NULL, 10);
    if (strcmp(construction, "ppv") != 0 && strcmp(construction, "alea") != 0) {
        fprintf(stderr, "construction inconnue : %s\n", construction);
        return 1;
    }

    if (instance_lire(argv[1], &inst) != 0)
        return 1;
    if (instance_choisir_distance(&inst, type) != 0) {
        instance_liberer(&inst);
        return 1;
    }

    ordre = malloc((size_t)inst.n * sizeof *ordre);
    if (ordre == NULL) {
        fprintf(stderr, "memoire insuffisante\n");
        instance_liberer(&inst);
        return 1;
    }

    if (strcmp(construction, "alea") == 0)
        code = init_aleatoire(&inst, ordre, graine);
    else
        code = init_plus_proche_voisin(&inst, ordre);
    if (code != 0) {
        free(ordre);
        instance_liberer(&inst);
        return 1;
    }

    if (tournee_creer(&t, &inst, ordre) != 0) {
        free(ordre);
        instance_liberer(&inst);
        return 1;
    }

    printf("instance %s (%d villes), construction %s\n", inst.nom, inst.n, construction);
    printf("longueur initiale : %.2f\n", t.longueur);

    tournee_liberer(&t);
    free(ordre);
    instance_liberer(&inst);
    return 0;
}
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
