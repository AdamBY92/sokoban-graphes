#include "Heuristique.h"
#include <cstdlib>   // std::abs
#include <climits>   // INT_MAX
#include <algorithm> // std::min

int distanceManhattan(std::pair<int, int> a, std::pair<int, int> b)
{
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}

int heuristiqueManhattan(std::vector<std::pair<int, int>>& caisses,
                         std::vector<std::pair<int, int>>& buts)
{
    if (buts.empty())
        return 0;

    int total = 0;

    for (auto caisse : caisses)
    {
        // On cherche le but le plus proche de cette caisse
        int distanceMin = INT_MAX;
        for (auto but : buts)
            distanceMin = std::min(distanceMin, distanceManhattan(caisse, but));

        total += distanceMin;
    }

    return total;
}
