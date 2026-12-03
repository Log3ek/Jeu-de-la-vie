// =============================================================================
// CellState.h
// Classe abstraite mère de la hiérarchie des états d'une cellule.
// Pas de .cpp : la classe n'a que des méthodes virtuelles pures.
// =============================================================================
//
// class CellState  (abstraite)
//   - virtual bool isAlive() const = 0;
//       -> indique si l'état correspond à une cellule vivante
//   - virtual const CellState& next(bool shouldLive) const = 0;
//       -> renvoie l'état suivant en fonction du verdict de la règle
//   - virtual ~CellState() = default;

#ifndef CELLSTATE_H
#define CELLSTATE_H

class CellState {
public:
    virtual bool isAlive() const = 0;
    virtual const CellState& next(bool shouldLive) const = 0;
    virtual ~CellState() = default;
};

#endif
