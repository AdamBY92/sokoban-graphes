#ifndef MAZE_H_INCLUDED
#define MAZE_H_INCLUDED

#include <string>
#include <vector>
#include "GraphicAllegro5.h"

// Max size for the field
#define NB_MAX_WIDTH     100
#define NB_MAX_HEIGHT    100

enum class SpriteType : unsigned char
{
    GROUND = ' ', OUTSIDE = 'X',
    WALL = '#', PLAYER = '@', PLAYER_ON_GOAL = '+',
    BOX = '$', BOX_PLACED = '*', GOAL = '.'
};

std::vector<std::pair<int,int>> neighbours = {
    {-1, 0}, // N (top)
    {1, 0}, // S (bottom)
    {0, -1}, // O (left)
    {0, 1}, // E (right)
};

class GraphicAllegro5;

enum Direction
{
    NONE = -1,
    TOP = 0, BOTTOM = 1, LEFT = 2, RIGHT = 3,
    TOP_LEFT = 4, TOP_RIGHT = 5, BOTTOM_LEFT = 6, BOTTOM_RIGHT = 7,
    DIRECTION_MAX = 4, DIRECTION_DIAGO_MAX = 8,
};

struct Square
{
    std::pair<int, int> position;
    SpriteType sprite;
};

class Maze
{
    private:
        std::vector<std::vector<Square>> m_field;
        std::pair<int, int> m_playerPosition;
        unsigned int m_lig = 0, m_col = 0; // size of field
        char m_playerDirection = RIGHT;
        std::vector<std::pair<int, int>> m_casesMortes; // affichage en rouge

    public:

        Maze(std::string levelPath);
        ~Maze() = default;

        bool updatePlayer(char dir);

        // Petits types (juste 2 int) : on les passe par VALEUR (copie),
        // pas besoin de reference ni de const pour ca, c'est plus simple.
        bool isWall(std::pair<int, int> position);
        bool isBox(std::pair<int, int> position);
        bool isGoal(std::pair<int, int> position);
        bool isFree(std::pair<int, int> position);

        bool pushBox(std::pair<int, int> position, char dir);

        bool isSolution();
        void generate(int nbLig, int nbCol);

        void playSolution(GraphicAllegro5& g, std::vector<char>& movesSolution);
        void draw(GraphicAllegro5& g);

        // Pour l'affichage : on donne a Maze la liste des cases mortes
        // (calculee une fois par detecterCasesMortes), et draw() les
        // dessinera en rouge a chaque frame.
        void setCasesMortes(std::vector<std::pair<int, int>>& casesMortes);

        unsigned int getNbLines() { return this->m_lig; }
        unsigned int getNbCols() { return this->m_col; }

        std::pair<int, int>& getPlayerPosition() { return this->m_playerPosition; }

        // Utile pour le Noeud (etat du jeu) : liste de toutes les positions de caisses
        std::vector<std::pair<int, int>> getBoxPositions();
        // Utile pour les heuristiques (distance aux buts)
        std::vector<std::pair<int, int>> getGoalPositions();
};

#endif // MAZE_H_INCLUDED
