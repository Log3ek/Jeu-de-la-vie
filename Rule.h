// =============================================================================
// Rule.h
// Hiérarchie des règles de calcul (indépendante de CellState).
// Pour changer de règle : créer une nouvelle classe qui hérite de Rule.
// Fichier header-only : les méthodes sont courtes, pas besoin de .cpp.
// =============================================================================
//
// class Rule  (abstraite)
//   - virtual bool shouldLive(bool alive, int aliveNeighbors) const = 0;
//       -> dit si la cellule doit être vivante à la génération suivante
//   - virtual ~Rule() = default;
//
// class ConwayRule : public Rule
//   - bool shouldLive(bool alive, int aliveNeighbors) const override;
//       -> cellule morte  : naît si exactement 3 voisines vivantes
//       -> cellule vivante : survit si 2 ou 3 voisines vivantes, sinon meurt
