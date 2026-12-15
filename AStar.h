#ifndef ASTAR_H_INCLUDED
#define ASTAR_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// A* (pseudocode du prof) : file a priorite triee par F = G + H (min-heap)
// - G = profondeur du noeud = nombre de coups deja joues depuis le depart
// - H = heuristique de Manhattan (caisses -> but le plus proche)
// Comme H ne surestime jamais le nombre de coups restants,
// A* trouve la solution la plus COURTE (comme le BFS) en explorant moins d'etats.
ResultatRecherche aStar(const Maze& mazeInitial);

#endif // ASTAR_H_INCLUDED
