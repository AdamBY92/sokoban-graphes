#include "AStar.h"
#include "Noeud.h"
#include "Heuristique.h"
#include <queue>
#include <unordered_map>

ResultatRecherche aStar(Maze& mazeInitial)
{
    ResultatRecherche resultat;

    struct Etat
    {
        Maze maze;
        std::vector<char> chemin;
        int g; // cout G : profondeur (nombre de coups joues)
        int h; // cout H : heuristique
        int f; // F = G + H
    };

    // priority_queue est un tas MAX par defaut : on inverse la comparaison
    // pour que l'etat avec le plus PETIT F sorte en premier (min-heap)
    struct ComparerF
    {
        bool operator()(Etat& a, Etat& b) { return a.f > b.f; }
    };

    // Les buts ne bougent jamais : on les recupere une seule fois
    auto buts = mazeInitial.getGoalPositions();

    std::priority_queue<Etat, std::vector<Etat>, ComparerF> file;

    // hashtable : pour chaque etat deja rencontre, on retient son G
    std::unordered_map<Noeud, int, NoeudHash> hashtable;

    Noeud noeudInitial(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    int h0 = heuristiqueManhattan(noeudInitial.boxPositions, buts);
    hashtable[noeudInitial] = 0;
    file.push(Etat{mazeInitial, {}, 0, h0, h0});

    while (!file.empty())
    {
        Etat noeud = file.top();
        file.pop();

        // Si on a trouve entre-temps un meilleur chemin vers cet etat,
        // cette entree de la file est perimee : on l'ignore
        Noeud cle(noeud.maze.getPlayerPosition(), noeud.maze.getBoxPositions());
        if (noeud.g > hashtable[cle])
            continue;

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

            int gV = noeud.g + 1;

            auto noeudExistant = hashtable.find(v);

            if (noeudExistant == hashtable.end() || noeudExistant->second > gV)
            {
                int hV = heuristiqueManhattan(v.boxPositions, buts);

                hashtable[v] = gV;

                std::vector<char> nouveauChemin = noeud.chemin;
                nouveauChemin.push_back(dir);
                file.push(Etat{suivant, nouveauChemin, gV, hV, gV + hV});
            }
        }
    }

    return resultat;
}
