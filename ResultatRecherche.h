#ifndef RESULTATRECHERCHE_H_INCLUDED
#define RESULTATRECHERCHE_H_INCLUDED

#include <vector>

// Resultat commun a tous les algos de recherche (BFS, Brute Force, DFS, A*, etc.)
// comme ca tout le monde (toi, Rayan, Samantha) utilise la meme structure
struct ResultatRecherche
{
    bool solutionTrouvee = false;
    std::vector<char> solution;        // liste de mouvements (TOP/BOTTOM/LEFT/RIGHT) pour resoudre
    unsigned int nbEtatsExplores = 0;  // pour les stats/comparaisons de Samantha
};

#endif // RESULTATRECHERCHE_H_INCLUDED
