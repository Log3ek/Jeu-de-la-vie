// =============================================================================
// AliveState.cpp
// Implémentation de AliveState.
// =============================================================================
//
// - AliveState::instance()
//     -> static AliveState s; return s;
// - AliveState::isAlive()
//     -> renvoie true
// - AliveState::next(bool shouldLive)
//     -> AliveState::instance() si shouldLive, sinon DeadState::instance()

#include "AliveState.h"
#include "DeadState.h"

const AliveState& AliveState::instance() {
    static AliveState s;
    return s;
}

bool AliveState::isAlive() const {
    return true;
}

const CellState& AliveState::next(bool shouldLive) const {
    return shouldLive ? static_cast<const CellState&>(AliveState::instance())
                      : static_cast<const CellState&>(DeadState::instance());
}
