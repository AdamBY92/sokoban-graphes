#include "BruteForce.h"

// Fonction recursive : essaie chaque direction, une par une, et revient en arriere
// (backtracking) si ca ne mene a rien. AUCUNE verification "deja visite" ici :
// c'est voulu, c'est ce qui fait que c'est "brute force" et pas BFS/DFS optimise.
static bool explorerBruteForce(Maze& maze, std::vector<char>& chemin, unsigned int profondeurMax, ResultatRecherche& resultat)
{
    resultat.nbEtatsExplores++;

    if (maze.isSolution())
    {
        resultat.solutionTrouvee = true;
        resultat.solution = chemin;
        return true;
    }

    if (chemin.size() >= profondeurMax)
        return false; // trop profond, on abandonne cette branche

    for (char dir = 0; dir < DIRECTION_MAX; ++dir)
    {
        Maze suivant = maze; // copie pour pouvoir backtracker facilement
        auto avant = suivant.getPlayerPosition();
        suivant.updatePlayer(dir);
        auto apres = suivant.getPlayerPosition();

        if (avant == apres)
            continue; // coup impossible (mur ou caisse bloquee)

        chemin.push_back(dir);

        if (explorerBruteForce(suivant, chemin, profondeurMax, resultat))
            return true; // solution trouvee plus bas, on remonte direct

        chemin.pop_back(); // backtrack : on annule ce coup et on essaie la direction suivante
    }

    return false;
}

ResultatRecherche bruteForce(const Maze& mazeInitial, unsigned int profondeurMax)
{
    ResultatRecherche resultat;
    std::vector<char> chemin;
    Maze copie = mazeInitial;

    explorerBruteForce(copie, chemin, profondeurMax, resultat);

    return resultat;
}
