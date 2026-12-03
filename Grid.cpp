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

// Pour les exceptions std::invalid_argument et std::out_of_range.
#include <stdexcept>
// Pour std::to_string dans les messages d'erreur.
#include <string>

Grid::Grid(int rows, int cols) : rows(rows), cols(cols) {
    // Robustesse : on refuse une grille vide ou de taille négative.
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("dimensions de grille invalides : "
                                    + std::to_string(rows) + " x "
                                    + std::to_string(cols));
    }
    // On crée rows * cols cellules ; le constructeur par défaut de Cell
    // les rend toutes mortes.
    cells.resize(static_cast<std::size_t>(rows) * cols);
}

bool Grid::isInside(int r, int c) const {
    // Vrai si la ligne et la colonne sont dans les bornes.
    return r >= 0 && r < rows && c >= 0 && c < cols;
}

Cell& Grid::getCell(int r, int c) {
    // On refuse un accès hors de la grille plutôt que de lire n'importe où
    // en mémoire.
    if (!isInside(r, c)) {
        throw std::out_of_range("cellule hors de la grille");
    }
    // Conversion (ligne, colonne) -> indice dans le tableau à plat.
    return cells[static_cast<std::size_t>(r) * cols + c];
}

const Cell& Grid::getCell(int r, int c) const {
    // Même chose que ci-dessus, en lecture seule.
    if (!isInside(r, c)) {
        throw std::out_of_range("cellule hors de la grille");
    }
    return cells[static_cast<std::size_t>(r) * cols + c];
}

int Grid::countAliveNeighbors(int r, int c) const {
    int count = 0;
    // On parcourt le carré 3 x 3 centré sur (r, c) : dr et dc vont de -1 à 1.
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            // On saute la case centrale : une cellule n'est pas sa propre voisine.
            if (dr == 0 && dc == 0) {
                continue;
            }
            // Coordonnées de la voisine.
            int nr = r + dr;
            int nc = c + dc;
            // Les cases hors de la grille sont ignorées (bordures).
            // On accède directement au tableau, la position étant déjà vérifiée.
            if (isInside(nr, nc) && cells[static_cast<std::size_t>(nr) * cols + nc].isAlive()) {
                ++count;
            }
        }
    }
    return count;
}

int Grid::getRows() const {
    return rows;
}

int Grid::getCols() const {
    return cols;
}

bool Grid::operator==(const Grid& other) const {
    // Deux grilles de tailles différentes ne peuvent pas être égales.
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    // On compare l'état de chaque cellule ; on s'arrête à la première différence.
    for (std::size_t i = 0; i < cells.size(); ++i) {
        if (cells[i].isAlive() != other.cells[i].isAlive()) {
            return false;
        }
    }
    // Aucune différence trouvée.
    return true;
}

bool Grid::operator!=(const Grid& other) const {
    // "Différent" est simplement le contraire de "égal".
    return !(*this == other);
}
