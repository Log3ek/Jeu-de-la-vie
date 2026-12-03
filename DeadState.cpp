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
