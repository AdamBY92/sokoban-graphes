#include "Dfs.h"
#include "Noeud.h"
#include <stack>
#include <unordered_set>

ResultatRecherche dfs(Maze& mazeInitial)
{
    ResultatRecherche resultat;

    struct Etat
    {
        Maze maze;
        std::vector<char> chemin;
    };

    std::stack<Etat> pile; // P : la seule difference avec le BFS (pile au lieu de file)
    std::unordered_set<Noeud, NoeudHash> visites;

    Noeud depart(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    visites.insert(depart);
    pile.push(Etat{mazeInitial, {}});

    while (!pile.empty())
    {
        Etat courant = pile.top();
        pile.pop();
        resultat.nbEtatsExplores++;

        if (courant.maze.isSolution())
        {
            resultat.solutionTrouvee = true;
            resultat.solution = courant.chemin;
            return resultat;
        }

        for (char dir = 0; dir < DIRECTION_MAX; ++dir)
        {
            Maze suivant = courant.maze;
            auto avant = suivant.getPlayerPosition();
            suivant.updatePlayer(dir);

            if (avant == suivant.getPlayerPosition())
                continue;

            Noeud etatSuivant(suivant.getPlayerPosition(), suivant.getBoxPositions());

            if (!visites.insert(etatSuivant).second)
                continue;

            std::vector<char> nouveauChemin = courant.chemin;
            nouveauChemin.push_back(dir);

            pile.push(Etat{suivant, nouveauChemin});
        }
    }

    return resultat;
}
