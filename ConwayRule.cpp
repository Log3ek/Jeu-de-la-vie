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
    // Cellule vivante : elle survit avec 2 ou 3 voisines, sinon elle meurt
    // (isolement avec 0 ou 1, surpopulation avec 4 ou plus).
    if (alive) {
        return aliveNeighbors == 2 || aliveNeighbors == 3;
    }
    // Cellule morte : elle naît avec exactement 3 voisines vivantes.
    return aliveNeighbors == 3;
}
