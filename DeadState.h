// =============================================================================
// DeadState.h
// État "mort" d'une cellule. Hérite de CellState.
// =============================================================================
//
// class DeadState : public CellState
//   - static const DeadState& instance();
//       -> renvoie l'unique instance, partagée par toutes les cellules
//   - bool isAlive() const override;
//   - const CellState& next(bool shouldLive) const override;

#ifndef DEADSTATE_H
#define DEADSTATE_H

#include "CellState.h"

class DeadState : public CellState {
private:
    DeadState() = default;
public:
    static const DeadState& instance();
    bool isAlive() const override;
    const CellState& next(bool shouldLive) const override;
};

#endif
