#include "Dfs.h"
#include "Noeud.h"
#include <stack>
#include <unordered_set>

ResultatRecherche dfs(const Maze& mazeInitial)
{
    ResultatRecherche resultat;

    // Meme principe que le BFS d'Adam : un etat = plateau + chemin pour y arriver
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

    // TANT QUE (P != vide)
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

        // On empile les voisins (TOP, BOTTOM, LEFT, RIGHT)
        for (char dir = 0; dir < DIRECTION_MAX; ++dir)
        {
            Maze suivant = courant.maze;
            auto avant = suivant.getPlayerPosition();
            suivant.updatePlayer(dir);

            if (avant == suivant.getPlayerPosition())
                continue; // coup impossible

            Noeud etatSuivant(suivant.getPlayerPosition(), suivant.getBoxPositions());

            if (!visites.insert(etatSuivant).second)
                continue; // deja visite

            std::vector<char> nouveauChemin = courant.chemin;
            nouveauChemin.push_back(dir);

            pile.push(Etat{suivant, nouveauChemin});
        }
    }

    return resultat; // pile vide : pas de solution
}
