#ifndef NOEUD_H_INCLUDED
#define NOEUD_H_INCLUDED

#include <vector>
#include <utility>
#include <algorithm>
#include <string>
#include <sstream>
#include <functional>

// Un Noeud represente un ETAT du jeu a un instant T :
// - la position du joueur
// - la position de toutes les caisses
// Deux Noeud sont "egaux" si le joueur est au meme endroit
// ET que les caisses sont exactement aux memes positions
// (peu importe l'ordre dans lequel on les a mises dans le vector).
struct Noeud
{
    std::pair<int, int> playerPosition;
    std::vector<std::pair<int, int>> boxPositions; // toujours garde TRIE (voir normalize())

    Noeud() = default;

    Noeud(const std::pair<int, int>& player, std::vector<std::pair<int, int>> boxes)
        : playerPosition(player), boxPositions(std::move(boxes))
    {
        normalize();
    }

    // Trie les caisses pour que l'ordre n'influence jamais la comparaison/la cle
    void normalize()
    {
        std::sort(boxPositions.begin(), boxPositions.end());
    }

    // Transforme l'etat en une chaine de caracteres UNIQUE (comme vu en cours,
    // exemple "Hello #i" avec un unordered_set<std::string>) :
    // deux etats identiques donneront toujours exactement la meme chaine.
    std::string cle() const
    {
        std::ostringstream oss;
        oss << playerPosition.first << "," << playerPosition.second;
        for (const auto& box : boxPositions)
        {
            oss << "|" << box.first << "," << box.second;
        }
        return oss.str();
    }

    bool operator==(const Noeud& other) const
    {
        return playerPosition == other.playerPosition
            && boxPositions == other.boxPositions;
    }

    bool operator!=(const Noeud& other) const
    {
        return !(*this == other);
    }
};

// Fonction de hash pour pouvoir mettre un Noeud dans un
// std::unordered_set<Noeud, NoeudHash> ou std::unordered_map<Noeud, ..., NoeudHash>.
// On reutilise simplement std::hash<std::string> (vu en cours) sur la cle() du Noeud :
// pas besoin de reinventer une fonction de hash maison.
struct NoeudHash
{
    std::size_t operator()(const Noeud& n) const
    {
        return std::hash<std::string>()(n.cle());
    }
};

#endif // NOEUD_H_INCLUDED
