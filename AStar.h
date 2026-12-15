#ifndef ASTAR_H_INCLUDED
#define ASTAR_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// A* (pseudocode du prof) : file a priorite triee par F = G + H (min-heap)
ResultatRecherche aStar(Maze& mazeInitial);

#endif // ASTAR_H_INCLUDED
