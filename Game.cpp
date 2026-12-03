// =============================================================================
// Game.cpp
// Implémentation de Game.
// =============================================================================
//
// - Game::Game(const Grid& initial, std::unique_ptr<Rule> rule)
//     -> grid = initial, buffer = copie de initial, generation = 0
// - Game::step()
//     pour chaque cellule (r, c) :
//       n     = grid.countAliveNeighbors(r, c)
//       vivra = rule->shouldLive(grid.getCell(r, c).isAlive(), n)
//       buffer.getCell(r, c).setState(grid.getCell(r, c).nextState(vivra))
//     changed = !(grid == buffer)
//     std::swap(grid, buffer)
//     ++generation
//     return changed
// - Game::getGrid()
// - Game::getGeneration()

#include "Game.h"

// Pour std::invalid_argument.
#include <stdexcept>
// Pour std::move et std::swap.
#include <utility>

Game::Game(const Grid& initial, std::unique_ptr<Rule> rule)
    // Les deux grilles partent de la grille initiale ; la règle est déplacée
    // (std::move) car un unique_ptr ne peut pas être copié.
    : grid(initial), buffer(initial), rule(std::move(rule)), generation(0) {
    // Robustesse : un jeu sans règle ne pourrait rien calculer.
    if (!this->rule) {
        throw std::invalid_argument("aucune règle fournie au jeu");
    }
}

bool Game::step() {
    // On parcourt toutes les cellules de la génération courante.
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            const Cell& cell = grid.getCell(r, c);
            // 1. La grille compte les voisines vivantes de la cellule.
            int neighbors = grid.countAliveNeighbors(r, c);
            // 2. La règle dit si la cellule doit vivre à la génération suivante.
            bool willLive = rule->shouldLive(cell.isAlive(), neighbors);
            // 3. L'état actuel donne l'état suivant (polymorphisme), qu'on
            //    écrit dans buffer, sans toucher à la grille courante.
            buffer.getCell(r, c).setState(cell.nextState(willLive));
        }
    }

    // On regarde si la nouvelle génération diffère de l'ancienne.
    bool changed = (grid != buffer);
    // On échange les deux grilles : buffer devient la génération courante.
    // std::swap échange les contenus des vectors sans les copier.
    std::swap(grid, buffer);
    ++generation;
    // false = rien n'a changé, l'automate est stable.
    return changed;
}

const Grid& Game::getGrid() const {
    return grid;
}

int Game::getGeneration() const {
    return generation;
}
