#include <stdio.h>
#include <time.h>    // j'ai pu voir l'utilisation de time sur linux man et chatgpt 
#include "solveur.h"


int solveur_recherche_locale(Parcours *t, const Instance *inst,
                             fct_mouvement mvt, stats_du_resol *stats)
{
    long compteur = 0;  // compter le nombre de mouvement
    int r;
    clock_t debut, fin;  // le type utilisé 

    if (t == NULL || inst == NULL || mvt == NULL || stats == NULL) // condition pour eviter de tout faire planter stay safe e
        return -1;

    debut = clock();  

    r = mvt(t, inst);  // si le mouvement nous dit qu'il reste encore une amelioration alors on continure 
    while (r == 1) {
        compteur++;
        r = mvt(t, inst);
    }

    fin = clock();

    stats->nb_mouvements = compteur; // on envoie au rapport voila la beauté de pointeur 
    stats->temps = (double)(fin - debut) / CLOCKS_PER_SEC; // pourquoi pas un entier?
    stats->longueur = longueur_parcours(inst, t);

    if (r == -1)
        return -1;
    return 0;
}