// =============================================================================
// DeadState.h
// État "mort" d'une cellule. Hérite de CellState.
// =============================================================================
//
// class DeadState : public CellState
//   - static const DeadState& instance();
//       -> renvoie l'unique instance, partagée par toutes les cellules
//   - bool isAlive() const override;
//   - const CellState& next(bool shouldLive) const override;

#pragma once

// On inclut la classe mère pour pouvoir en hériter.
#include "CellState.h"

// DeadState hérite publiquement de CellState.
class DeadState : public CellState {
public:
    // Renvoie l'unique objet DeadState, partagé par toutes les cellules mortes.
    static const DeadState& instance();

    // Redéfinitions des méthodes virtuelles pures de CellState.
    bool isAlive() const override;
    const CellState& next(bool shouldLive) const override;

private:
    // Constructeur privé : seule instance() peut créer l'objet.
    DeadState() = default;
};
