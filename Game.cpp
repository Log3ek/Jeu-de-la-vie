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
#include <utility>

Game::Game(const Grid& initial, std::unique_ptr<Rule> rule)
    : grid(initial), buffer(initial), rule(std::move(rule)), generation(0) {}

bool Game::step() {
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            int neighbors = grid.countAliveNeighbors(r, c);
            bool shouldLive = rule->shouldLive(grid.getCell(r, c).isAlive(), neighbors);
            buffer.getCell(r, c).setState(grid.getCell(r, c).nextState(shouldLive));
        }
    }

    bool changed = !(grid == buffer);
    std::swap(grid, buffer);
    ++generation;
    return changed;
}

const Grid& Game::getGrid() const { return grid; }
int Game::getGeneration() const { return generation; }
