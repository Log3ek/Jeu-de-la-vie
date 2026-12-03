// =============================================================================
// Cell.cpp
// Implémentation de Cell.
// =============================================================================
//
// - Cell::Cell(bool alive)
//     -> state pointe vers AliveState::instance() ou DeadState::instance()
// - Cell::isAlive()
//     -> return state->isAlive();
// - Cell::nextState(bool shouldLive)
//     -> return state->next(shouldLive);   (appel polymorphe)
// - Cell::setState(const CellState& s)
//     -> state = &s;

#include "Cell.h"
#include "AliveState.h"
#include "DeadState.h"

Cell::Cell(bool alive) : state(alive ? static_cast<const CellState*>(&AliveState::instance())
                                     : static_cast<const CellState*>(&DeadState::instance())) {}

bool Cell::isAlive() const {
    return state->isAlive();
}

const CellState& Cell::nextState(bool shouldLive) const {
    return state->next(shouldLive);
}

void Cell::setState(const CellState& s) {
    state = &s;
}
