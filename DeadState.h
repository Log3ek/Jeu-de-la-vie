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
