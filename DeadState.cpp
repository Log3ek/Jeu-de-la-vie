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
// AliveState est nécessaire car next() peut renvoyer l'état "vivant".
#include "AliveState.h"

const DeadState& DeadState::instance() {
    // Créé une seule fois au premier appel, puis toujours le même objet.
    static const DeadState state;
    return state;
}

bool DeadState::isAlive() const {
    // Un état mort n'est pas vivant.
    return false;
}

const CellState& DeadState::next(bool shouldLive) const {
    // Si la règle dit que la cellule doit vivre, elle naît.
    if (shouldLive) {
        return AliveState::instance();
    }
    // Sinon, elle reste morte.
    return DeadState::instance();
}
