#include "BestFirst.h"
#include "Noeud.h"
#include "Heuristique.h"
#include <queue>
#include <unordered_set>

ResultatRecherche bestFirstSearch(Maze& mazeInitial)
{
    ResultatRecherche resultat;

    struct Etat
    {
        Maze maze;
        std::vector<char> chemin;
        int h; // cout H : heuristique
    };

    struct ComparerH
    {
        bool operator()(Etat& a, Etat& b) { return a.h > b.h; }
    };

    auto buts = mazeInitial.getGoalPositions();

    std::priority_queue<Etat, std::vector<Etat>, ComparerH> file;

    std::unordered_set<Noeud, NoeudHash> hashtable;

    Noeud noeudInitial(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    hashtable.insert(noeudInitial);
    file.push(Etat{mazeInitial, {}, heuristiqueManhattan(noeudInitial.boxPositions, buts)});

    while (!file.empty())
    {
        Etat noeud = file.top();
        file.pop();
        resultat.nbEtatsExplores++;

        if (noeud.maze.isSolution())
        {
            resultat.solutionTrouvee = true;
            resultat.solution = noeud.chemin;
            return resultat;
        }

        for (char dir = 0; dir < DIRECTION_MAX; ++dir)
        {
            Maze suivant = noeud.maze;
            auto avant = suivant.getPlayerPosition();
            suivant.updatePlayer(dir);

            if (avant == suivant.getPlayerPosition())
                continue;

            Noeud v(suivant.getPlayerPosition(), suivant.getBoxPositions());

            if (hashtable.find(v) == hashtable.end())
            {
                int hV = heuristiqueManhattan(v.boxPositions, buts);

                hashtable.insert(v);

                std::vector<char> nouveauChemin = noeud.chemin;
                nouveauChemin.push_back(dir);
                file.push(Etat{suivant, nouveauChemin, hV});
            }
        }
    }

    return resultat;
}
