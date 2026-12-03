// =============================================================================
// ConwayRule.cpp
// Implémentation de ConwayRule.
// =============================================================================
//
// - ConwayRule::shouldLive(bool alive, int aliveNeighbors)
//     -> cellule morte   : vivra si exactement 3 voisines vivantes
//     -> cellule vivante : vivra si 2 ou 3 voisines vivantes, sinon meurt

#include "ConwayRule.h"

bool ConwayRule::shouldLive(bool alive, int aliveNeighbors) const {
    if (alive)
        return aliveNeighbors == 2 || aliveNeighbors == 3;
    return aliveNeighbors == 3;
}
