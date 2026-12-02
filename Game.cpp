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
