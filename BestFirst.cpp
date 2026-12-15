#include "BestFirst.h"
#include "Noeud.h"
#include "Heuristique.h"
#include <queue>
#include <unordered_set>

ResultatRecherche bestFirstSearch(const Maze& mazeInitial)
{
    ResultatRecherche resultat;

    // Un element de la file = plateau + chemin pour y arriver + son cout H
    struct Etat
    {
        Maze maze;
        std::vector<char> chemin;
        int h; // cout H : heuristique
    };

    // priority_queue est un tas MAX par defaut : on inverse la comparaison
    // pour que l'etat avec le plus PETIT H sorte en premier (min-heap)
    struct ComparerH
    {
        bool operator()(const Etat& a, const Etat& b) const { return a.h > b.h; }
    };

    // Les buts ne bougent jamais : on les recupere une seule fois
    const auto buts = mazeInitial.getGoalPositions();

    // file <- vide
    std::priority_queue<Etat, std::vector<Etat>, ComparerH> file;

    // hashtable des etats deja rencontres
    std::unordered_set<Noeud, NoeudHash> hashtable;

    // noeudInitial <- creation du noeud initial ; ajouter(file, noeudInitial)
    Noeud noeudInitial(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    hashtable.insert(noeudInitial);
    file.push(Etat{mazeInitial, {}, heuristiqueManhattan(noeudInitial.boxPositions, buts)});

    // TANT QUE file non vide
    while (!file.empty())
    {
        // noeud <- recuperer(file) : celui qui a le plus petit H
        Etat noeud = file.top();
        file.pop();
        resultat.nbEtatsExplores++;

        // SI solution(noeud) : return solution(noeud)
        if (noeud.maze.isSolution())
        {
            resultat.solutionTrouvee = true;
            resultat.solution = noeud.chemin;
            return resultat;
        }

        // POUR TOUS les voisins v de noeud (TOP, BOTTOM, LEFT, RIGHT)
        for (char dir = 0; dir < DIRECTION_MAX; ++dir)
        {
            // v <- creation du nouveau noeud (on joue le coup sur une copie)
            Maze suivant = noeud.maze;
            auto avant = suivant.getPlayerPosition();
            suivant.updatePlayer(dir);

            if (avant == suivant.getPlayerPosition())
                continue; // coup impossible : le joueur n'a pas bouge

            Noeud v(suivant.getPlayerPosition(), suivant.getBoxPositions());

            // SI existe(hashtable, v) = 0 : le noeud n'existe pas dans la table de hachage
            if (hashtable.find(v) == hashtable.end())
            {
                // calculerHeuristique(v)
                int hV = heuristiqueManhattan(v.boxPositions, buts);

                // ajouter(hashtable, v) ; ajouter(file, v)
                hashtable.insert(v);

                std::vector<char> nouveauChemin = noeud.chemin;
                nouveauChemin.push_back(dir);
                file.push(Etat{suivant, nouveauChemin, hV});
            }
        }
    }

    // File vide : pas de solution
    return resultat;
}
