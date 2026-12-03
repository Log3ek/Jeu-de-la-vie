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

// Pour std::max, std::min et std::clamp.
#include <algorithm>
// Pour construire le titre de la fenêtre.
#include <string>

// Constantes visibles uniquement dans ce fichier.
namespace {
const int MIN_DELAY_MS = 10;        // délai minimum (vitesse maximale)
const int MAX_DELAY_MS = 2000;      // délai maximum (vitesse minimale)
const int DELAY_STEP_MS = 25;       // pas de réglage à chaque appui de touche
const int MAX_WINDOW_SIZE = 1000;   // taille maximale de la fenêtre, en pixels
}  // namespace

GuiMode::GuiMode(int cellSize, int delayMs, int maxIterations)
    // On borne les valeurs reçues pour éviter une taille nulle ou un délai absurde.
    : cellSize(std::max(1, cellSize)),
      delayMs(std::clamp(delayMs, MIN_DELAY_MS, MAX_DELAY_MS)),
      maxIterations(maxIterations),
      paused(false) {}

void GuiMode::run(Game& game) {
    const Grid& grid = game.getGrid();

    // Si la grille est grande, on réduit la taille des cases pour que la
    // fenêtre tienne à l'écran.
    int largestSide = std::max(grid.getRows(), grid.getCols());
    cellSize = std::max(1, std::min(cellSize, MAX_WINDOW_SIZE / largestSide));

    // Création de la fenêtre : largeur = colonnes x taille d'une case,
    // hauteur = lignes x taille d'une case.
    window.create(sf::VideoMode(static_cast<unsigned int>(grid.getCols() * cellSize),
                                static_cast<unsigned int>(grid.getRows() * cellSize)),
                  "Jeu de la vie");
    // On limite l'affichage à 60 images par seconde.
    window.setFramerateLimit(60);

    // Le chronomètre mesure le temps écoulé depuis la dernière itération.
    sf::Clock clock;
    bool stable = false;
    updateTitle(game, stable);

    // Boucle principale : tourne tant que la fenêtre est ouverte.
    while (window.isOpen()) {
        // 1. On traite les actions de l'utilisateur.
        handleEvents();

        // 2. On calcule une génération si la simulation n'est ni en pause,
        //    ni stable, ni au maximum, et si le délai est écoulé.
        //    On ne bloque pas avec un sleep : la fenêtre reste réactive.
        bool canStep = !paused && !stable && game.getGeneration() < maxIterations;
        if (canStep && clock.getElapsedTime().asMilliseconds() >= delayMs) {
            stable = !game.step();
            clock.restart();
            updateTitle(game, stable);
        }

        // 3. On redessine la grille.
        draw(game.getGrid());
    }
}

void GuiMode::handleEvents() {
    sf::Event event;
    // On vide la file des événements reçus depuis le dernier passage.
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            // Clic sur la croix de la fenêtre.
            window.close();
        } else if (event.type == sf::Event::KeyPressed) {
            switch (event.key.code) {
                case sf::Keyboard::Up:
                case sf::Keyboard::Add:
                    // Accélérer : on réduit le délai, sans descendre sous le minimum.
                    delayMs = std::max(MIN_DELAY_MS, delayMs - DELAY_STEP_MS);
                    break;
                case sf::Keyboard::Down:
                case sf::Keyboard::Subtract:
                    // Ralentir : on augmente le délai, sans dépasser le maximum.
                    delayMs = std::min(MAX_DELAY_MS, delayMs + DELAY_STEP_MS);
                    break;
                case sf::Keyboard::Space:
                    // Pause / reprise.
                    paused = !paused;
                    break;
                case sf::Keyboard::Escape:
                    // Quitter.
                    window.close();
                    break;
                default:
                    break;
            }
        }
    }
}

void GuiMode::draw(const Grid& grid) {
    // On efface l'image précédente (fond noir).
    window.clear(sf::Color::Black);

    // Un seul rectangle, réutilisé pour chaque cellule vivante.
    // On laisse 1 pixel d'écart entre les cases quand elles sont assez grandes.
    float size = cellSize > 2 ? cellSize - 1.0f : static_cast<float>(cellSize);
    sf::RectangleShape shape(sf::Vector2f(size, size));
    shape.setFillColor(sf::Color::White);

    // On dessine uniquement les cellules vivantes.
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (grid.getCell(r, c).isAlive()) {
                // x dépend de la colonne, y de la ligne.
                shape.setPosition(static_cast<float>(c * cellSize),
                                  static_cast<float>(r * cellSize));
                window.draw(shape);
            }
        }
    }

    // On affiche à l'écran l'image qu'on vient de dessiner.
    window.display();
}

void GuiMode::updateTitle(const Game& game, bool stable) {
    // Titre de base : numéro de génération et délai actuel.
    std::string title = "Jeu de la vie - generation " + std::to_string(game.getGeneration())
                        + " - delai " + std::to_string(delayMs) + " ms";
    // On précise pourquoi la simulation est arrêtée, le cas échéant.
    if (stable) {
        title += " - stable";
    } else if (game.getGeneration() >= maxIterations) {
        title += " - maximum atteint";
    } else if (paused) {
        title += " - pause";
    }
    window.setTitle(title);
}
