// =============================================================================
// GuiMode.h
// Interface graphique SFML, découplée de la logique métier.
// Seule classe du programme qui dépend de SFML.
// =============================================================================
//
// class GuiMode
//   - attributs privés : sf::RenderWindow window, int cellSize, int delayMs,
//                        int maxIterations
//   - GuiMode(int cellSize, int delayMs, int maxIterations);
//   - void run(Game& game);
//   - void handleEvents();          (privée)
//   - void draw(const Grid& grid);  (privée)
