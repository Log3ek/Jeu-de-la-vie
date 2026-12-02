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
