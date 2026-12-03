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
