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

#pragma once

// Cell manipule des CellState, on a donc besoin de sa déclaration.
#include "CellState.h"

class Cell {
public:
    // "explicit" empêche une conversion automatique d'un bool en Cell.
    // Par défaut (sans argument), la cellule est morte.
    explicit Cell(bool alive = false);

    // Demande à l'état si la cellule est vivante.
    bool isAlive() const;

    // Demande à l'état actuel quel sera l'état suivant (appel polymorphe).
    const CellState& nextState(bool shouldLive) const;

    // Change l'état de la cellule.
    void setState(const CellState& state);

private:
    // Pointeur vers l'état partagé (AliveState ou DeadState).
    // La cellule ne le possède pas : elle ne doit jamais le supprimer.
    const CellState* state;
};
