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
// DeadState est nécessaire car next() peut renvoyer l'état "mort".
#include "DeadState.h"

const AliveState& AliveState::instance() {
    // Variable statique locale : créée une seule fois, au premier appel,
    // puis la même est renvoyée à chaque appel suivant.
    static const AliveState state;
    return state;
}

bool AliveState::isAlive() const {
    // Un état vivant est... vivant.
    return true;
}

const CellState& AliveState::next(bool shouldLive) const {
    // Si la règle dit que la cellule doit vivre, elle reste vivante.
    if (shouldLive) {
        return AliveState::instance();
    }
    // Sinon, elle meurt.
    return DeadState::instance();
}
