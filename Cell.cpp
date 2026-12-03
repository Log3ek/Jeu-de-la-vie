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
// Il faut connaître les deux états concrets pour initialiser la cellule.
#include "AliveState.h"
#include "DeadState.h"

Cell::Cell(bool alive) {
    // On fait pointer la cellule vers l'état unique correspondant.
    if (alive) {
        state = &AliveState::instance();
    } else {
        state = &DeadState::instance();
    }
}

bool Cell::isAlive() const {
    // Appel polymorphe : AliveState répond true, DeadState répond false.
    return state->isAlive();
}

const CellState& Cell::nextState(bool shouldLive) const {
    // Appel polymorphe : c'est l'état actuel qui décide de l'état suivant.
    return state->next(shouldLive);
}

void Cell::setState(const CellState& newState) {
    // On mémorise l'adresse du nouvel état.
    state = &newState;
}
