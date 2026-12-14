#include "Bfs.h"
#include "Noeud.h"
#include <queue>
#include <unordered_set>

ResultatRecherche bfs(const Maze& mazeInitial)
{
    ResultatRecherche resultat;

    // Un element de la file = un etat complet du plateau (copie de Maze) + le chemin parcouru pour y arriver
    struct Etat
    {
        Maze maze;
        std::vector<char> chemin;
    };

    std::queue<Etat> file; // F dans le pseudocode du prof
    std::unordered_set<Noeud, NoeudHash> visites;

    // On enfile le depart
    Noeud depart(mazeInitial.getPlayerPosition(), mazeInitial.getBoxPositions());
    visites.insert(depart);
    file.push(Etat{mazeInitial, {}});

    // TANT QUE (F != vide)
    while (!file.empty())
    {
        Etat courant = file.front();
        file.pop();
        resultat.nbEtatsExplores++;

        if (courant.maze.isSolution())
        {
            resultat.solutionTrouvee = true;
            resultat.solution = courant.chemin;
            return resultat;
        }

        // On regarde les 4 voisins (TOP, BOTTOM, LEFT, RIGHT)
        for (char dir = 0; dir < DIRECTION_MAX; ++dir)
        {
            Maze suivant = courant.maze; // on simule le coup sur une copie
            auto avant = suivant.getPlayerPosition();
            suivant.updatePlayer(dir);
            auto apres = suivant.getPlayerPosition();

            if (avant == apres)
                continue; // coup impossible (mur, ou caisse bloquee) : le joueur n'a pas bouge

            Noeud etatSuivant(suivant.getPlayerPosition(), suivant.getBoxPositions());

            if (visites.find(etatSuivant) != visites.end())
                continue; // deja visite, on ne remet pas dans la file

            visites.insert(etatSuivant);

            std::vector<char> nouveauChemin = courant.chemin;
            nouveauChemin.push_back(dir);

            file.push(Etat{suivant, nouveauChemin});
        }
    }

    // File vide, aucun etat solution trouve : pas de solution
    return resultat;
}
