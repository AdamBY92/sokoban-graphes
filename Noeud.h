#ifndef NOEUD_H_INCLUDED
#define NOEUD_H_INCLUDED

#include <vector>
#include <utility>
#include <algorithm>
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

    // Trie les caisses pour que l'ordre n'influence jamais la comparaison/le hash
    void normalize()
    {
        std::sort(boxPositions.begin(), boxPositions.end());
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
// std::unordered_set<Noeud, NoeudHash> ou std::unordered_map<Noeud, ..., NoeudHash>
struct NoeudHash
{
    std::size_t operator()(const Noeud& n) const
    {
        std::size_t h = std::hash<int>()(n.playerPosition.first);
        hashCombine(h, n.playerPosition.second);

        for (const auto& box : n.boxPositions)
        {
            hashCombine(h, box.first);
            hashCombine(h, box.second);
        }

        return h;
    }

private:
    // Classique "boost::hash_combine" pour melanger plusieurs valeurs dans un seul hash
    static void hashCombine(std::size_t& seed, int value)
    {
        seed ^= std::hash<int>()(value) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
};

#endif // NOEUD_H_INCLUDED
