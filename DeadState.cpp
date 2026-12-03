// =============================================================================
// DeadState.cpp
// Implémentation de DeadState.
// =============================================================================
//
// - DeadState::instance()
//     -> static DeadState s; return s;
// - DeadState::isAlive()
//     -> renvoie false
// - DeadState::next(bool shouldLive)
//     -> AliveState::instance() si shouldLive, sinon DeadState::instance()

#include "DeadState.h"
#include "AliveState.h"

const DeadState& DeadState::instance() {
    static DeadState s;
    return s;
}

bool DeadState::isAlive() const {
    return false;
}

const CellState& DeadState::next(bool shouldLive) const {
    return shouldLive ? static_cast<const CellState&>(AliveState::instance())
                      : static_cast<const CellState&>(DeadState::instance());
}
