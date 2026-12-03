// =============================================================================
// GuiMode.cpp
// Implémentation de GuiMode (adaptation orientée objet de l'exemple SFML).
// =============================================================================
//
// - GuiMode::GuiMode(int cellSize, int delayMs, int maxIterations)
// - GuiMode::run(Game& game)
//     ouvre la fenêtre (taille = colonnes x lignes x cellSize)
//     tant que la fenêtre est ouverte :
//       handleEvents()
//       si la grille n'est pas stable et le maximum pas atteint : game.step()
//       draw(game.getGrid())
//       attendre delayMs millisecondes
// - GuiMode::handleEvents()
//     -> fermeture de la fenêtre, touches pour accélérer / ralentir
// - GuiMode::draw(const Grid& grid)
//     -> dessine un carré pour chaque cellule vivante
