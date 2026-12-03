// =============================================================================
// ConwayRule.h
// Règle classique du jeu de la vie de Conway. Hérite de Rule.
// =============================================================================
//
// class ConwayRule : public Rule
//   - bool shouldLive(bool alive, int aliveNeighbors) const override;

#pragma once

// On inclut la classe mère pour pouvoir en hériter.
#include "Rule.h"

// ConwayRule hérite publiquement de Rule.
class ConwayRule : public Rule {
public:
    // Redéfinition de la méthode virtuelle pure de Rule.
    bool shouldLive(bool alive, int aliveNeighbors) const override;
};
