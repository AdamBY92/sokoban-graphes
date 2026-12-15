#ifndef DFS_H_INCLUDED
#define DFS_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Parcours en profondeur (DFS) dans le graphe des etats du jeu, avec une pile.
ResultatRecherche dfs(Maze& mazeInitial);

#endif // DFS_H_INCLUDED
