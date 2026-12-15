#ifndef HEURISTIQUE_H_INCLUDED
#define HEURISTIQUE_H_INCLUDED

#include <vector>
#include <utility>

// Distance de Manhattan entre 2 cases : |difference de lignes| + |difference de colonnes|
int distanceManhattan(const std::pair<int, int>& a, const std::pair<int, int>& b);

// Heuristique h(n) pour Best First Search et A* :
// pour chaque caisse, on prend la distance de Manhattan jusqu'au but le PLUS PROCHE,
// puis on additionne pour toutes les caisses.
// - h = 0 quand toutes les caisses sont sur un but
// - plus h est petit, plus l'etat "semble" proche de la solution
// Les buts ne bougent jamais : on les recupere une seule fois avec maze.getGoalPositions()
int heuristiqueManhattan(const std::vector<std::pair<int, int>>& caisses,
                         const std::vector<std::pair<int, int>>& buts);

#endif // HEURISTIQUE_H_INCLUDED
