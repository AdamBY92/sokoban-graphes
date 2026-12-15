#include "AStar.h"
#include "Noeud.h"
#include "Heuristique.h"
#include <queue>
#include <unordered_map>

ResultatRecherche aStar(const Maze& mazeInitial)
{
    ResultatRecherche resultat;

    // Un element de la file = plateau + chemin pour y arriver + ses couts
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
        bool operator()(const Etat& a, const Etat& b) const { return a.f > b.f; }
    };

    // Les buts ne bougent jamais : on les recupere une seule fois
    const auto buts = mazeInitial.getGoalPositions();

    // file <- vide
    std::priority_queue<Etat, std::vector<Etat>, ComparerF> file;

    // hashtable : pour chaque etat deja rencontre, on retient son G
    // (pour savoir plus tard si on a trouve un meilleur chemin vers lui)
    std::unordered_map<Noeud, int, NoeudHash> hashtable;

    // noeudInitial <- creation du noeud initial ; ajouter(file, noeudInitial)
    Noeud noeudInitial(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    int h0 = heuristiqueManhattan(noeudInitial.boxPositions, buts);
    hashtable[noeudInitial] = 0;
    file.push(Etat{mazeInitial, {}, 0, h0, h0});

    // TANT QUE file non vide
    while (!file.empty())
    {
        // noeud <- recuperer(file) : celui qui a le plus petit F
        Etat noeud = file.top();
        file.pop();

        // Si on a trouve entre-temps un meilleur chemin vers cet etat,
        // cette entree de la file est perimee : on l'ignore
        Noeud cle(noeud.maze.getPlayerPosition(), noeud.maze.getBoxPositions());
        if (noeud.g > hashtable[cle])
            continue;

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

            // calculerProfondeur(v) : cout G
            int gV = noeud.g + 1;

            auto noeudExistant = hashtable.find(v);

            // SI existe(hashtable, v) = 0  -> le noeud n'est pas dans la table
            // SINON SI noeudExistant.g > v.g -> on a trouve un meilleur chemin
            // (sinon : ne rien faire, le doublon est plus profond que celui de la table)
            if (noeudExistant == hashtable.end() || noeudExistant->second > gV)
            {
                // calculerHeuristique(v) : cout H
                int hV = heuristiqueManhattan(v.boxPositions, buts);

                // ajouter(hashtable, v) (remplace l'ancien G s'il existait)
                hashtable[v] = gV;

                // ajouter(file, v)
                std::vector<char> nouveauChemin = noeud.chemin;
                nouveauChemin.push_back(dir);
                file.push(Etat{suivant, nouveauChemin, gV, hV, gV + hV});
            }
        }
    }

    // File vide : pas de solution
    return resultat;
}
