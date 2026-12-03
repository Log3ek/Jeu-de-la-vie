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

#include "Grid.h"

Grid::Grid(int rows, int cols) : rows(rows), cols(cols), cells(static_cast<size_t>(rows) * cols, Cell(false)) {
    if (rows <= 0 || cols <= 0)
        throw std::invalid_argument("Les dimensions de la grille doivent être positives.");
}

Cell& Grid::getCell(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols)
        throw std::out_of_range("Coordonnées de cellule hors de la grille.");
    return cells[static_cast<size_t>(r) * cols + c];
}

const Cell& Grid::getCell(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols)
        throw std::out_of_range("Coordonnées de cellule hors de la grille.");
    return cells[static_cast<size_t>(r) * cols + c];
}

int Grid::countAliveNeighbors(int r, int c) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && getCell(nr, nc).isAlive())
                ++count;
        }
    }
    return count;
}

int Grid::getRows() const { return rows; }
int Grid::getCols() const { return cols; }

bool Grid::operator==(const Grid& other) const {
    if (rows != other.rows || cols != other.cols) return false;
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            if (getCell(r, c).isAlive() != other.getCell(r, c).isAlive())
                return false;
    return true;
}
