#ifndef BRUTEFORCE_H_INCLUDED
#define BRUTEFORCE_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Recherche brute force : explore TOUTES les combinaisons de coups possibles,
// sans aucune optimisation (pas de liste de visites, pas d'heuristique).
// On limite juste la profondeur (nombre de coups max) pour que ca termine.
ResultatRecherche bruteForce(Maze& mazeInitial, unsigned int profondeurMax);

#endif // BRUTEFORCE_H_INCLUDED
