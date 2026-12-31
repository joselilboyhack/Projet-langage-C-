**parcours.c** 



gère l'ordre dans lequel on visite les villes. Il ne cherche pas le chemin le plus court, il représente seulement un parcours.



Par exemple, avec 4 villes, le parcours {2, 0, 3, 1} signifie :



2 → 0 → 3 → 1 → retour à 2



Il fait trois choses :



creer\_parcours: enregistre cet ordre en mémoire et vérifie que chaque ville apparaît exactement une fois. {2, 0, 2, 1} serait refusé, car la ville 2 est répétée et la 3 manque.

longueur\_parcours: calcule la distance totale du parcours, retour compris.

liberer\_parcours: libère la mémoire quand on a fini.



initialisation.c 



répond à une question : par quel ordre de villes commencer ? La recherche locale ne part pas de rien, elle a besoin d'une première tournée à améliorer.



Il propose deux méthodes :



initialisation\_aleatoire mélange les villes au hasard. C'est très rapide, mais le parcours est très long.

initialisation\_plus\_proche\_voisin part d'une ville et va à chaque fois à la plus proche non visitée. C'est plus lent, mais le parcours est bien plus court.



Par exemple, avec des villes aux positions 0, 10, 3 et 6 sur une ligne :



un ordre au hasard comme 0 → 10 → 3 → 6 → 0 mesure 26 ;

le plus proche voisin donne 0 → 3 → 6 → 10 → 0, qui mesure 20.



Le fichier remplit seulement un tableau avec l'ordre des villes. main.c le passe ensuite à creer\_parcours, puis le solveur l'améliore.





main.c

Exemple:

./tsp berlin52.tsp arrondie plusprochevoisin 2opt



Il vérifie la commande. S'il manque des informations, il explique comment utiliser le programme et s'arrête.

Il comprend tes choix. arrondie désigne la distance arrondie, et 2opt le mouvement qui servira plus tard.

Il demande à instance de lire les villes. On obtient les coordonnées des 52 villes.

Il prépare un tableau vide de 52 cases pour l'ordre de visite.

Il le fait remplir. Avec plusprochevoisin, c'est initialisation qui choisit à chaque fois la ville la plus proche.

Il demande à parcours de créer le parcours, qui vérifie que chaque ville y est une seule fois.

Il affiche la longueur de départ.

Il confie le parcours au solveur, qui applique le 2-opt tant que le parcours raccourcit.

Il affiche le résultat : longueur finale, nombre de mouvements et temps.(une structure Resultat dans le solveur normalement)

Il range tout en libérant la mémoire.



En résumé



lire les villes → faire un premier parcours → l'améliorer → afficher → libérer



Si une étape échoue, on n'exécute pas les suivantes : un message est affiché, la mémoire déjà réservée est libérée, et le programme se termine avec EXIT\_FAILURE.





