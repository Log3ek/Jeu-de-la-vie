// =============================================================================
// AliveState.h
// État "vivant" d'une cellule. Hérite de CellState.
// =============================================================================
//
// class AliveState : public CellState
//   - static const AliveState& instance();
//       -> renvoie l'unique instance, partagée par toutes les cellules
//   - bool isAlive() const override;
//   - const CellState& next(bool shouldLive) const override;

#ifndef ALIVESTATE_H
#define ALIVESTATE_H

#include "CellState.h"

class AliveState : public CellState {
private:
    AliveState() = default;
public:
    static const AliveState& instance();
    bool isAlive() const override;
    const CellState& next(bool shouldLive) const override;
};

#endif
