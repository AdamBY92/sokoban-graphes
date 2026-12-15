#ifndef DEADLOCKDETECTOR_H_INCLUDED
#define DEADLOCKDETECTOR_H_INCLUDED

#include "Maze.h"
#include <vector>
#include <utility>

// Detection de deadlock STATIQUE : on precalcule, une seule fois au debut
// (avant meme de lancer un algo de recherche), la liste des "cases mortes"
// du plateau = des cases d'ou une caisse ne pourra PLUS JAMAIS atteindre
// un but, quoi qu'on fasse.
//
// Deux regles utilisees :
// 1) Deadlock de COIN : les 2 axes (vertical ET horizontal) sont bloques
//    par un mur adjacent sur la case elle-meme (mur au-dessus OU en-dessous,
//    ET mur a gauche OU a droite) => la caisse ne peut plus bouger du tout.
// 2) Deadlock LE LONG D'UN MUR : un seul axe est bloque (ex: mur au-dessus),
//    mais en regardant TOUT le segment de cases contre ce mur (borne par
//    d'autres murs), si aucune de ces cases n'est un but, la caisse peut
//    bien glisser le long du mur mais ne pourra JAMAIS s'en echapper pour
//    atteindre un but ailleurs => tout le segment est mort, pas seulement
//    les coins.
std::vector<std::pair<int, int>> detecterCasesMortes(const Maze& maze);

// Verifie si l'etat ACTUEL du plateau contient une caisse (pas encore sur
// un but) posee sur une case morte. Si oui => cet etat est un deadlock,
// inutile de continuer a l'explorer dans un algo de recherche (BFS, A*...).
bool estEnDeadlock(const Maze& maze, const std::vector<std::pair<int, int>>& casesMortes);

#endif // DEADLOCKDETECTOR_H_INCLUDED
