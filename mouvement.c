#include <stdio.h>
#include "tournee.h"
#include "instance.h"

define EPSILON 1e^9 // EPSILON AUSSI PETIT Qu'il soit 

static void inverser_segment(tournee *t, int debut, int fin)
{
    int tmp;

    while (debut < fin) {
        tmp = t->ville[debut];
        t->ville[debut] = t->ville[fin];  // c'est mieux de montre le fonctionnemnt  de moodification d'arret car on inverse notre segment
        t->ville[fin] = tmp;

        t->pos[t->ville[debut]] = debut;
        t->pos[t->ville[fin]] = fin;

        debut++;
        fin--;
    }
}


int mouvement_2opt(tournee *t, const instance *inst) // Je sais pas comment t'as ecrit l'instance donc tu peux modifier apres 
{
    int i, j;
    int a, b, c, d;
    double delta;

    if (t == NULL || inst == NULL || t->n < 4)  // bah si on a pas plus de 4 ville et instance null 
        return 0;

    for (i = 0; i < t->n; i++) {
        for (j = i + 2; j < t->n; j++) { // cette iteration pour eviter les arret adjacente où il y a aucune amelioration et on reste avec la mm connection 

            if (i == 0 && j == t->n - 1) // c'est pour eviter les arret cote à cote de 0 et le dernkier 
                continue;

            a = t->ville[i];
            b = t->ville[(i + 1) % t->n];
            c = t->ville[j];
            d = t->ville[(j + 1) % t->n];

            delta = inst->dist(a, c)
                  + inst->dist(b, d)
                  - inst->dist(a, b)
                  - inst->dist(c, d);

            if (delta < 0.0) {   // intuition mathematique et grace au td sur type 
                inverser_segment(t, i + 1, j); // on donne à la fonction inverse notre segment d'inverse
                t->longueur += delta;
                return 1;
            }
        }
    }
    return 0;

}

int mouvement_oropt(tournee *t, const instance *inst)  //l'objectif de ce mouvement est de prendre 1,2 etc le prendre pour le deplace sa postion dans la tournee
{
    int taille, debut, fin;  // bah ici le nb d'arret veut-on deplacer debut ou commence l'arret et fini
    int s1, s2, p, q;  

    if (t == NULL || inst == NULL)  // Toujoiurs la mm condition de verification de  si la tournnee st null ou instance est NUll alors  errreur 
        return -1;

    for (taille = 1; taille <= 3; taille++) {
        for (debut = 0; debut + taille <= t->n; debut++) {
            fin = debut + taille - 1;

            s1 = t->ville[debut];
            s2 = t->ville[fin];

            if (debut == 0)
                p = t->ville[t->n - 1];
            else
                p = t->ville[debut - 1];

            q = t->ville[(fin + 1) % t->n];
        }
    }
    return 0;
}