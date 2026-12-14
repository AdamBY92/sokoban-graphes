#include "DeadlockDetector.h"

std::vector<std::pair<int, int>> detecterCasesMortes(const Maze& maze)
{
    std::vector<std::pair<int, int>> casesMortes;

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

    for (int i = 0; i < nbLig; ++i)
    {
        for (int j = 0; j < nbCol; ++j)
        {
            const std::pair<int, int> p = {i, j};

            if (maze.isWall(p) || maze.isGoal(p))
                continue; // un mur n'est pas une case jouable, un but n'est jamais mort

            const bool bloqueVertical   = estMur(i - 1, j) || estMur(i + 1, j);
            const bool bloqueHorizontal = estMur(i, j - 1) || estMur(i, j + 1);

            if (bloqueVertical && bloqueHorizontal)
            {
                casesMortes.push_back(p);
            }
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
