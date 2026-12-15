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
struct Noeud
{
    std::pair<int, int> playerPosition;
    std::vector<std::pair<int, int>> boxPositions; // toujours garde TRIE (voir normalize())

    Noeud() = default;

    // Types simples : on passe par valeur, pas de reference/const necessaire ici.
    Noeud(std::pair<int, int> player, std::vector<std::pair<int, int>> boxes)
        : playerPosition(player), boxPositions(std::move(boxes))
    {
        normalize();
    }

    // Trie les caisses pour que l'ordre n'influence jamais la comparaison/la cle
    void normalize()
    {
        std::sort(boxPositions.begin(), boxPositions.end());
    }

    // Transforme l'etat en une chaine de caracteres UNIQUE (vu en cours,
    // exemple "Hello #i" avec un unordered_set<std::string>).
    //
    // ATTENTION : ce "const" ne peut PAS etre enleve. std::unordered_set et
    // std::unordered_map stockent leurs elements comme des Noeud CONSTANTS
    // (on n'a pas le droit de modifier une cle une fois rangee dans la table,
    // sinon la table de hachage serait cassee). La bibliotheque standard a donc
    // besoin d'appeler cle() sur un Noeud const, ce qui n'est possible QUE si
    // cle() est elle-meme declaree const. Ce n'est pas nous qui ajoutons de la
    // complexite : c'est une regle du C++ pour que std::unordered_set/map
    // fonctionnent.
    std::string cle() const
    {
        std::ostringstream oss;
        oss << playerPosition.first << "," << playerPosition.second;
        for (auto box : boxPositions)
        {
            oss << "|" << box.first << "," << box.second;
        }
        return oss.str();
    }

    // Meme raison que cle() ci-dessus : operator== doit rester const pour que
    // std::unordered_set<Noeud, NoeudHash> puisse comparer deux Noeud entre eux.
    bool operator==(const Noeud& other) const
    {
        return playerPosition == other.playerPosition
            && boxPositions == other.boxPositions;
    }

    bool operator!=(Noeud& other)
    {
        return !(*this == other);
    }
};

// Fonction de hash pour pouvoir mettre un Noeud dans un
// std::unordered_set<Noeud, NoeudHash> ou std::unordered_map<Noeud, ..., NoeudHash>.
// On reutilise simplement std::hash<std::string> (vu en cours) sur la cle() du Noeud.
//
// Meme remarque que pour cle() : "const Noeud& n" et le "const" final sont
// imposes par la bibliotheque standard (le Noeud a hacher peut etre une cle
// deja stockee, donc constante), pas un choix de notre part.
struct NoeudHash
{
    std::size_t operator()(const Noeud& n) const
    {
        return std::hash<std::string>()(n.cle());
    }
};

#endif // NOEUD_H_INCLUDED
