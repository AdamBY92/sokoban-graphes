#ifndef DFS_H_INCLUDED
#define DFS_H_INCLUDED

#include "Maze.h"
#include "ResultatRecherche.h"

// Parcours en profondeur (DFS) dans le graphe des etats du jeu, avec une pile.
// On va le plus loin possible dans une branche avant de revenir en arriere.
// Trouve UNE solution (si elle existe) mais PAS forcement la plus courte,
// contrairement au BFS. Utilise en general moins de memoire que le BFS.
ResultatRecherche dfs(const Maze& mazeInitial);

#endif // DFS_H_INCLUDED
