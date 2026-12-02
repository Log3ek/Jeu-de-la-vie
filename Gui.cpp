// =============================================================================
// Gui.cpp
// Implémentation de GuiMode (adaptation orientée objet de l'exemple SFML fourni).
// =============================================================================
//
// GuiMode
//   - GuiMode::GuiMode(int cellSize, int delayMs)
//   - GuiMode::run(Game& game)
//       ouvre la fenêtre (taille = colonnes x lignes x cellSize)
//       tant que la fenêtre est ouverte :
//         handleEvents()
//         si la grille n'est pas stable et le maximum pas atteint : game.step()
//         draw(game.getGrid())
//         attendre delayMs millisecondes
//   - GuiMode::handleEvents()
//   - GuiMode::draw(const Grid& grid)
