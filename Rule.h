// =============================================================================
// Rule.h
// Classe abstraite mère de la hiérarchie des règles de calcul
// (indépendante de CellState). Pour changer de règle : créer une nouvelle
// classe qui hérite de Rule.
// Pas de .cpp : la classe n'a que des méthodes virtuelles pures.
// =============================================================================
//
// class Rule  (abstraite)
//   - virtual bool shouldLive(bool alive, int aliveNeighbors) const = 0;
//       -> dit si la cellule doit être vivante à la génération suivante
//   - virtual ~Rule() = default;
