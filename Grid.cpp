// =============================================================================
// Grid.cpp
// Implémentation de Grid.
// =============================================================================
//
// - Grid::Grid(int rows, int cols)
//     -> crée rows * cols cellules mortes
// - Grid::getCell(int r, int c)
//     -> return cells[r * cols + c];
// - Grid::countAliveNeighbors(int r, int c)
//     -> parcourt les 8 cases autour de (r, c), ignore celles hors de la
//        grille, compte les vivantes
// - Grid::getRows() / Grid::getCols()
// - Grid::operator==(const Grid& other)
//     -> mêmes dimensions et même état pour chaque cellule
//        (sert à détecter que la grille est stable)
