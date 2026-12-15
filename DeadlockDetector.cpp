#include "DeadlockDetector.h"

// Hors du plateau = considere comme un mur (securite, normalement les
// niveaux sont toujours entoures de murs). Fonction normale (pas de lambda,
// pas vu en cours).
static bool estMur(Maze& maze, int nbLig, int nbCol, int i, int j)
{
    if (i < 0 || j < 0 || i >= nbLig || j >= nbCol)
        return true;
    return maze.isWall({i, j});
}

std::vector<std::pair<int, int>> detecterCasesMortes(Maze& maze)
{
    int nbLig = (int)maze.getNbLines();
    int nbCol = (int)maze.getNbCols();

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

            bool bloqueVertical   = estMur(maze, nbLig, nbCol, i - 1, j) || estMur(maze, nbLig, nbCol, i + 1, j);
            bool bloqueHorizontal = estMur(maze, nbLig, nbCol, i, j - 1) || estMur(maze, nbLig, nbCol, i, j + 1);

            if (bloqueVertical && bloqueHorizontal)
            {
                morte[i][j] = true;
            }
        }
    }

    // 2) Deadlock le LONG D'UN MUR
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
                if (!estMur(maze, nbLig, nbCol, i - 1, jj)) toutMurAuDessus  = false;
                if (!estMur(maze, nbLig, nbCol, i + 1, jj)) toutMurEnDessous = false;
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
                if (!estMur(maze, nbLig, nbCol, ii, j - 1)) toutMurAGauche = false;
                if (!estMur(maze, nbLig, nbCol, ii, j + 1)) toutMurADroite = false;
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

bool estEnDeadlock(Maze& maze, std::vector<std::pair<int, int>>& casesMortes)
{
    for (auto caisse : maze.getBoxPositions())
    {
        // Si la caisse est deja sur un but, elle n'est pas en deadlock
        if (maze.isGoal(caisse))
            continue;

        for (auto caseMorte : casesMortes)
        {
            if (caisse == caseMorte)
                return true;
        }
    }

    return false;
}
