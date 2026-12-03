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

#pragma once

// std::vector pour stocker les cellules.
#include <vector>

#include "Cell.h"

class Grid {
public:
    // Crée une grille de rows x cols cellules mortes.
    // Lève std::invalid_argument si une dimension est nulle ou négative.
    Grid(int rows, int cols);

    // Accès à une cellule, en modification puis en lecture seule (const).
    // Lève std::out_of_range si (r, c) est hors de la grille.
    Cell& getCell(int r, int c);
    const Cell& getCell(int r, int c) const;

    // Compte les voisines vivantes parmi les 8 cases autour de (r, c).
    int countAliveNeighbors(int r, int c) const;

    // Dimensions de la grille.
    int getRows() const;
    int getCols() const;

    // Comparaison de deux grilles (sert à détecter que l'automate est stable).
    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    int rows;
    int cols;
    // Cellules rangées "à plat" : la cellule (r, c) est à l'indice r * cols + c.
    // Une seule zone mémoire contiguë, plus rapide qu'un vector de vectors.
    std::vector<Cell> cells;

    // Vérifie que (r, c) est à l'intérieur de la grille.
    bool isInside(int r, int c) const;
};
