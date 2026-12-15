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
//    par un mur adjacent sur la case elle-meme.
// 2) Deadlock LE LONG D'UN MUR : un seul axe est bloque, mais si tout le
//    segment de cases contre ce mur ne contient aucun but, la caisse ne
//    pourra jamais s'en echapper : tout le segment est mort.
std::vector<std::pair<int, int>> detecterCasesMortes(Maze& maze);

// Verifie si l'etat ACTUEL du plateau contient une caisse (pas encore sur
// un but) posee sur une case morte.
bool estEnDeadlock(Maze& maze, std::vector<std::pair<int, int>>& casesMortes);

#endif // DEADLOCKDETECTOR_H_INCLUDED
