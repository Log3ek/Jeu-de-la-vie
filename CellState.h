// =============================================================================
// CellState.h
// Hiérarchie des états d'une cellule (polymorphisme d'héritage).
// Fichier header-only : les méthodes sont courtes, pas besoin de .cpp.
// =============================================================================
//
// class CellState  (abstraite)
//   - virtual bool isAlive() const = 0;
//       -> indique si l'état correspond à une cellule vivante
//   - virtual const CellState& next(bool shouldLive) const = 0;
//       -> renvoie l'état suivant en fonction du verdict de la règle
//   - virtual ~CellState() = default;
//
// class AliveState : public CellState
//   - static const AliveState& instance();
//       -> renvoie l'unique instance partagée par toutes les cellules
//   - bool isAlive() const override;              -> renvoie true
//   - const CellState& next(bool shouldLive) const override;
//       -> AliveState si shouldLive, sinon DeadState
//
// class DeadState : public CellState
//   - static const DeadState& instance();
//       -> renvoie l'unique instance partagée par toutes les cellules
//   - bool isAlive() const override;              -> renvoie false
//   - const CellState& next(bool shouldLive) const override;
//       -> AliveState si shouldLive, sinon DeadState
