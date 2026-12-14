#ifndef BFS_H_INCLUDED
#define BFS_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Parcours en largeur (BFS) dans le graphe des etats du jeu.
// Garantit de trouver la solution la plus COURTE (en nombre de coups)
// car on explore niveau par niveau, comme vu en cours.
ResultatRecherche bfs(const Maze& mazeInitial);

#endif // BFS_H_INCLUDED
