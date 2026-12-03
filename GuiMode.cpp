// =============================================================================
// GuiMode.cpp
// Implémentation de GuiMode (adaptation orientée objet de l'exemple SFML).
// =============================================================================
//
// - GuiMode::GuiMode(int cellSize, int delayMs, int maxIterations)
// - GuiMode::run(Game& game)
//     ouvre la fenêtre (taille = colonnes x lignes x cellSize)
//     tant que la fenêtre est ouverte :
//       handleEvents()
//       si la grille n'est pas stable et le maximum pas atteint : game.step()
//       draw(game.getGrid())
//       attendre delayMs millisecondes
// - GuiMode::handleEvents()
//     -> fermeture de la fenêtre, touches pour accélérer / ralentir
// - GuiMode::draw(const Grid& grid)
//     -> dessine un carré pour chaque cellule vivante

#include "GuiMode.h"
#include <SFML/Window/Keyboard.hpp>
#include <algorithm>

GuiMode::GuiMode(int cellSize, int delayMs, int maxIterations)
    : window(), cellSize(cellSize), delayMs(delayMs), maxIterations(maxIterations) {}

void GuiMode::handleEvents() {
    sf::Event event{};
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up)
                delayMs = std::max(10, delayMs - 25);
            else if (event.key.code == sf::Keyboard::Down)
                delayMs = std::min(2000, delayMs + 25);
        }
    }
}

void GuiMode::draw(const Grid& grid) {
    window.clear(sf::Color::Black);
    sf::RectangleShape square(sf::Vector2f(static_cast<float>(cellSize - 1),
                                           static_cast<float>(cellSize - 1)));
    square.setFillColor(sf::Color::White);

    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (grid.getCell(r, c).isAlive()) {
                square.setPosition(static_cast<float>(c * cellSize),
                                   static_cast<float>(r * cellSize));
                window.draw(square);
            }
        }
    }
    window.display();
}

void GuiMode::run(Game& game) {
    window.create(sf::VideoMode(static_cast<unsigned>(game.getGrid().getCols() * cellSize),
                                static_cast<unsigned>(game.getGrid().getRows() * cellSize)),
                  "Jeu de la vie");
    sf::Clock clock;

    while (window.isOpen() && game.getGeneration() < maxIterations) {
        handleEvents();
        if (game.step())
            draw(game.getGrid());
        else
            draw(game.getGrid());
        sf::sleep(sf::milliseconds(delayMs));
    }
}
