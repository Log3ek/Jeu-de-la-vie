// =============================================================================
// Game.h
// Déclarations de la logique métier : Cell, Grid, Game, et des entrées/sorties
// fichier : GridIO. Aucune dépendance à SFML ici.
// =============================================================================
//
// class Cell
//   - attribut : const CellState* state   (pointe vers AliveState ou DeadState)
//   - Cell(bool alive);
//   - bool isAlive() const;
//   - const CellState& nextState(bool shouldLive) const;
//       -> demande à son état quel sera l'état suivant
//   - void setState(const CellState& s);
//
// class Grid
//   - attributs : int rows, int cols, std::vector<Cell> cells  (tableau à plat)
//   - Grid(int rows, int cols);
//   - Cell& getCell(int r, int c);  /  const Cell& getCell(int r, int c) const;
//   - int countAliveNeighbors(int r, int c) const;
//       -> compte les 8 voisines vivantes (sans sortir de la grille)
//   - int getRows() const;
//   - int getCols() const;
//   - bool operator==(const Grid& other) const;
//       -> sert à détecter que la grille est stable
//
// class Game
//   - attributs : Grid grid, Grid buffer, std::unique_ptr<Rule> rule,
//                 int generation
//   - Game(const Grid& initial, std::unique_ptr<Rule> rule);
//   - bool step();
//       -> calcule la génération suivante dans buffer, échange grid et buffer,
//          renvoie false si la grille n'a pas changé
//   - const Grid& getGrid() const;
//   - int getGeneration() const;
//
// class GridIO
//   - static Grid read(const std::string& path);
//       -> lit le fichier d'entrée (lignes/colonnes puis matrice de 0 et 1),
//          lève une exception si le fichier est absent ou mal formé
//   - static void write(const Grid& grid, const std::string& path);
//       -> écrit la grille au même format que le fichier d'entrée
