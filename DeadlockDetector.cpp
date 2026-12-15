#include "DeadlockDetector.h"

std::vector<std::pair<int, int>> detecterCasesMortes(const Maze& maze)
{
    const int nbLig = (int)maze.getNbLines();
    const int nbCol = (int)maze.getNbCols();

    // Hors du plateau = considere comme un mur (securite, normalement
    // les niveaux sont toujours entoures de murs)
    auto estMur = [&](int i, int j) -> bool
    {
        if (i < 0 || j < 0 || i >= nbLig || j >= nbCol)
            return true;
        return maze.isWall({i, j});
    };

    // Grille des cases mortes (pour eviter les doublons / recalculs)
    std::vector<std::vector<bool>> morte(nbLig, std::vector<bool>(nbCol, false));

    // 1) Deadlock de COIN : les 2 axes (vertical ET horizontal) sont
    //    bloques par un mur adjacent sur la case elle-meme.
    for (int i = 0; i < nbLig; ++i)
    {
        for (int j = 0; j < nbCol; ++j)
        {
            if (maze.isWall({i, j}) || maze.isGoal({i, j}))
                continue;

            const bool bloqueVertical   = estMur(i - 1, j) || estMur(i + 1, j);
            const bool bloqueHorizontal = estMur(i, j - 1) || estMur(i, j + 1);

            if (bloqueVertical && bloqueHorizontal)
            {
                morte[i][j] = true;
            }
        }
    }

    // 2) Deadlock le LONG D'UN MUR : une caisse collee contre un mur
    //    (un seul axe bloque, par ex. mur au-dessus sur toute la rangee)
    //    peut glisser le long de ce mur, mais si AUCUN but ne se trouve
    //    nulle part sur ce segment, elle ne pourra jamais s'en echapper :
    //    tout le segment est alors mort, pas seulement les coins.

    // --- Segments HORIZONTAUX (rangees bloquees par un mur au-dessus OU en-dessous) ---
    for (int i = 0; i < nbLig; ++i)
    {
        int j = 0;
        while (j < nbCol)
        {
            if (maze.isWall({i, j})) { ++j; continue; }

            int j0 = j;
            while (j < nbCol && !maze.isWall({i, j})) { ++j; }
            int j1 = j - 1; // segment [i][j0..j1], borne par des murs (ou le bord)

            bool toutMurAuDessus  = true;
            bool toutMurEnDessous = true;
            bool contientBut      = false;

            for (int jj = j0; jj <= j1; ++jj)
            {
                if (!estMur(i - 1, jj)) toutMurAuDessus  = false;
                if (!estMur(i + 1, jj)) toutMurEnDessous = false;
                if (maze.isGoal({i, jj})) contientBut = true;
            }

            if ((toutMurAuDessus || toutMurEnDessous) && !contientBut)
            {
                for (int jj = j0; jj <= j1; ++jj)
                {
                    if (!maze.isGoal({i, jj}))
                        morte[i][jj] = true;
                }
            }
        }
    }

    // --- Segments VERTICAUX (colonnes bloquees par un mur a gauche OU a droite) ---
    for (int j = 0; j < nbCol; ++j)
    {
        int i = 0;
        while (i < nbLig)
        {
            if (maze.isWall({i, j})) { ++i; continue; }

            int i0 = i;
            while (i < nbLig && !maze.isWall({i, j})) { ++i; }
            int i1 = i - 1; // segment [i0..i1][j]

            bool toutMurAGauche = true;
            bool toutMurADroite = true;
            bool contientBut     = false;

            for (int ii = i0; ii <= i1; ++ii)
            {
                if (!estMur(ii, j - 1)) toutMurAGauche = false;
                if (!estMur(ii, j + 1)) toutMurADroite = false;
                if (maze.isGoal({ii, j})) contientBut = true;
            }

            if ((toutMurAGauche || toutMurADroite) && !contientBut)
            {
                for (int ii = i0; ii <= i1; ++ii)
                {
                    if (!maze.isGoal({ii, j}))
                        morte[ii][j] = true;
                }
            }
        }
    }

    // Conversion de la grille en liste de positions
    std::vector<std::pair<int, int>> casesMortes;
    for (int i = 0; i < nbLig; ++i)
    {
        for (int j = 0; j < nbCol; ++j)
        {
            if (morte[i][j])
                casesMortes.push_back({i, j});
        }
    }

    return casesMortes;
}

bool estEnDeadlock(const Maze& maze, const std::vector<std::pair<int, int>>& casesMortes)
{
    for (const auto& caisse : maze.getBoxPositions())
    {
        // Si la caisse est deja sur un but, elle n'est pas en deadlock
        if (maze.isGoal(caisse))
            continue;

        for (const auto& caseMorte : casesMortes)
        {
            if (caisse == caseMorte)
                return true;
        }
    }

    return false;
}
