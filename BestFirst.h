#ifndef BESTFIRST_H_INCLUDED
#define BESTFIRST_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Best First Search (pseudocode du prof) : file a priorite triee par cout H (min-heap)
// - H = heuristique de Manhattan (caisses -> but le plus proche)
// On developpe toujours l'etat qui SEMBLE le plus proche de la solution (algo glouton).
// Tres rapide en general, mais la solution n'est PAS forcement la plus courte
// (contrairement a A*, on ne tient pas compte des coups deja joues).
ResultatRecherche bestFirstSearch(const Maze& mazeInitial);

#endif // BESTFIRST_H_INCLUDED
