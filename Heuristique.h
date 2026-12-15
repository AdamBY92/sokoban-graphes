#ifndef HEURISTIQUE_H_INCLUDED
#define HEURISTIQUE_H_INCLUDED

#include <vector>
#include <utility>

// Distance de Manhattan entre 2 cases (type simple : passage par valeur)
int distanceManhattan(std::pair<int, int> a, std::pair<int, int> b);

// Heuristique h(n) pour Best First Search et A* :
// pour chaque caisse, on prend la distance de Manhattan jusqu'au but le PLUS PROCHE,
// puis on additionne pour toutes les caisses.
int heuristiqueManhattan(std::vector<std::pair<int, int>>& caisses,
                         std::vector<std::pair<int, int>>& buts);

#endif // HEURISTIQUE_H_INCLUDED
