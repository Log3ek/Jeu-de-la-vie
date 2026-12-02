// =============================================================================
// Gui.h
// Interface graphique SFML, découplée de la logique métier.
// Seule partie du programme qui dépend de SFML.
// =============================================================================
//
// class GuiMode
//   - attributs : sf::RenderWindow window, int cellSize, int delayMs
//   - GuiMode(int cellSize, int delayMs);
//   - void run(Game& game);
//       -> ouvre la fenêtre et lance la boucle : événements, calcul, dessin,
//          attente du délai
//   - void handleEvents();       (privée)
//       -> fermeture de la fenêtre, touches pour accélérer / ralentir
//   - void draw(const Grid& grid);   (privée)
//       -> dessine les cellules vivantes
