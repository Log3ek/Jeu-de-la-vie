// =============================================================================
// Grid.h
// La grille rectangulaire de cellules.
// =============================================================================
//
// class Grid
//   - attributs privés : int rows, int cols, std::vector<Cell> cells
//       (tableau à plat : la cellule (r, c) est à l'indice r * cols + c)
//   - Grid(int rows, int cols);
//   - Cell& getCell(int r, int c);
//   - const Cell& getCell(int r, int c) const;
//   - int countAliveNeighbors(int r, int c) const;
//   - int getRows() const;
//   - int getCols() const;
//   - bool operator==(const Grid& other) const;
