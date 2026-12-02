// =============================================================================
// Game.cpp
// Implémentation des classes déclarées dans Game.h.
// =============================================================================
//
// Cell
//   - Cell::Cell(bool alive)
//   - Cell::isAlive()
//   - Cell::nextState(bool shouldLive)
//   - Cell::setState(const CellState& s)
//
// Grid
//   - Grid::Grid(int rows, int cols)
//   - Grid::getCell(int r, int c)          -> accès à cells[r * cols + c]
//   - Grid::countAliveNeighbors(int r, int c)
//   - Grid::getRows() / Grid::getCols()
//   - Grid::operator==(const Grid& other)
//
// Game
//   - Game::Game(const Grid& initial, std::unique_ptr<Rule> rule)
//   - Game::step()
//       pour chaque cellule (r, c) :
//         n      = grid.countAliveNeighbors(r, c)
//         vivra  = rule->shouldLive(cellule.isAlive(), n)
//         buffer.getCell(r, c).setState(cellule.nextState(vivra))
//       changed = !(grid == buffer) ; swap(grid, buffer) ; ++generation
//   - Game::getGrid() / Game::getGeneration()
//
// GridIO
//   - GridIO::read(const std::string& path)
//   - GridIO::write(const Grid& grid, const std::string& path)
