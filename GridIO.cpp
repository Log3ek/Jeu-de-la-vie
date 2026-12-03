// =============================================================================
// GridIO.cpp
// Implémentation de GridIO.
// =============================================================================
//
// - GridIO::read(const std::string& path)
//     -> 1re ligne : nombre de lignes et de colonnes
//     -> puis la matrice de 0 (mort) et 1 (vivant)
//     -> lève une exception si le fichier est introuvable, si les dimensions
//        sont incohérentes ou si une valeur n'est ni 0 ni 1
// - GridIO::write(const Grid& grid, const std::string& path)
//     -> écrit la grille au même format que le fichier d'entrée

#include "GridIO.h"
#include <fstream>
#include <stdexcept>

Grid GridIO::read(const std::string& path) {
    std::ifstream input(path);
    if (!input)
        throw std::runtime_error("Fichier introuvable : " + path);

    int rows, cols;
    if (!(input >> rows >> cols) || rows <= 0 || cols <= 0)
        throw std::runtime_error("Dimensions invalides dans le fichier : " + path);

    Grid grid(rows, cols);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int value;
            if (!(input >> value) || (value != 0 && value != 1))
                throw std::runtime_error("Grille invalide : seule une valeur 0 ou 1 est attendue.");
            grid.getCell(r, c).setState(value == 1
                ? static_cast<const CellState&>(AliveState::instance())
                : static_cast<const CellState&>(DeadState::instance()));
        }
    }

    int extra;
    if (input >> extra)
        throw std::runtime_error("Dimensions incohérentes : la grille contient des données supplémentaires.");
    return grid;
}

void GridIO::write(const Grid& grid, const std::string& path) {
    std::ofstream output(path);
    if (!output)
        throw std::runtime_error("Impossible d'écrire le fichier : " + path);

    output << grid.getRows() << ' ' << grid.getCols() << '\n';
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c) output << ' ';
            output << (grid.getCell(r, c).isAlive() ? 1 : 0);
        }
        output << '\n';
    }
}
