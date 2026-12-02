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
