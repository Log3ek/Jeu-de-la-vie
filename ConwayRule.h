// =============================================================================
// ConwayRule.h
// Règle classique du jeu de la vie de Conway. Hérite de Rule.
// =============================================================================
//
// class ConwayRule : public Rule
//   - bool shouldLive(bool alive, int aliveNeighbors) const override;

#ifndef CONWAYRULE_H
#define CONWAYRULE_H

#include "Rule.h"

class ConwayRule : public Rule {
public:
    bool shouldLive(bool alive, int aliveNeighbors) const override;
};

#endif
