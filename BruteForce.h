#ifndef BRUTEFORCE_H_INCLUDED
#define BRUTEFORCE_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Recherche brute force : explore TOUTES les combinaisons de coups possibles,
// sans aucune optimisation (pas de liste de visites, pas d'heuristique).
// On limite juste la profondeur (nombre de coups max) pour que ca termine.
// But pedagogique : montrer (avec les stats de Samantha) a quel point c'est
// plus lent que le BFS/DFS qui eux evitent de revisiter un etat deja vu.
ResultatRecherche bruteForce(const Maze& mazeInitial, unsigned int profondeurMax);

#endif // BRUTEFORCE_H_INCLUDED
