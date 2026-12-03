// =============================================================================
// Cell.h
// Une case de la grille. Elle ne stocke pas de booléen : elle pointe vers
// son état (AliveState ou DeadState).
// =============================================================================
//
// class Cell
//   - attribut privé : const CellState* state
//   - Cell(bool alive = false);
//   - bool isAlive() const;
//   - const CellState& nextState(bool shouldLive) const;
//   - void setState(const CellState& s);

#ifndef CELL_H
#define CELL_H

#include "CellState.h"

class Cell {
private:
    const CellState* state;
public:
    explicit Cell(bool alive = false);
    bool isAlive() const;
    const CellState& nextState(bool shouldLive) const;
    void setState(const CellState& s);
};

#endif
