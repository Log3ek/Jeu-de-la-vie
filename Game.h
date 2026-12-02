// =============================================================================
// Game.h
// Le moteur de la simulation.
// =============================================================================
//
// class Game
//   - attributs privés : Grid grid, Grid buffer, std::unique_ptr<Rule> rule,
//                        int generation
//   - Game(const Grid& initial, std::unique_ptr<Rule> rule);
//   - bool step();
//       -> calcule la génération suivante, renvoie false si rien n'a changé
//   - const Grid& getGrid() const;
//   - int getGeneration() const;
