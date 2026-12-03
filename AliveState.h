// =============================================================================
// AliveState.h
// État "vivant" d'une cellule. Hérite de CellState.
// =============================================================================
//
// class AliveState : public CellState
//   - static const AliveState& instance();
//       -> renvoie l'unique instance, partagée par toutes les cellules
//   - bool isAlive() const override;
//   - const CellState& next(bool shouldLive) const override;

#pragma once

// On inclut la classe mère pour pouvoir en hériter.
#include "CellState.h"

// AliveState hérite publiquement de CellState.
class AliveState : public CellState {
public:
    // Méthode statique : on l'appelle sans objet, AliveState::instance().
    // Elle renvoie toujours le même objet unique (aucune allocation par cellule).
    static const AliveState& instance();

    // "override" : le compilateur vérifie qu'on redéfinit bien une méthode
    // virtuelle de CellState.
    bool isAlive() const override;
    const CellState& next(bool shouldLive) const override;

private:
    // Constructeur privé : personne ne peut créer d'autre AliveState,
    // seule instance() en a le droit.
    AliveState() = default;
};
