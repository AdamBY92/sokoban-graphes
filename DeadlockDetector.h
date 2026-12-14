#ifndef DEADLOCKDETECTOR_H_INCLUDED
#define DEADLOCKDETECTOR_H_INCLUDED

#include "Maze.h"
#include <vector>
#include <utility>

// Detection de deadlock STATIQUE : on precalcule, une seule fois au debut
// (avant meme de lancer un algo de recherche), la liste des "cases mortes"
// du plateau = des cases ou, si une caisse y est poussee, elle ne pourra
// PLUS JAMAIS etre deplacee (donc plus jamais amenee sur un but).
//
// Regle utilisee (deadlock de coin, le classique en Sokoban) :
// une caisse posee sur une case qui n'est pas un but est bloquee pour
// toujours si son axe vertical ET son axe horizontal sont tous les deux
// bloques par un mur adjacent :
//   - mur au-dessus OU en-dessous => la caisse ne peut plus jamais bouger
//     verticalement (dans les 2 cas le joueur ne peut pas se mettre sur
//     la case manquante pour pousser)
//   - mur a gauche OU a droite => pareil a l'horizontale
// Si les 2 axes sont bloques en meme temps => case morte.
std::vector<std::pair<int, int>> detecterCasesMortes(const Maze& maze);

// Verifie si l'etat ACTUEL du plateau contient une caisse (pas encore sur
// un but) posee sur une case morte. Si oui => cet etat est un deadlock,
// inutile de continuer a l'explorer dans un algo de recherche (BFS, A*...).
bool estEnDeadlock(const Maze& maze, const std::vector<std::pair<int, int>>& casesMortes);

#endif // DEADLOCKDETECTOR_H_INCLUDED
