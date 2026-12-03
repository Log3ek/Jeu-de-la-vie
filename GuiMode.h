// =============================================================================
// GuiMode.h
// Interface graphique SFML, découplée de la logique métier.
// Seule classe du programme qui dépend de SFML.
// =============================================================================
//
// class GuiMode
//   - attributs privés : sf::RenderWindow window, int cellSize, int delayMs,
//                        int maxIterations
//   - GuiMode(int cellSize, int delayMs, int maxIterations);
//   - void run(Game& game);
//   - void handleEvents();          (privée)
//   - void draw(const Grid& grid);  (privée)

#pragma once

// Bibliothèque graphique SFML : seule cette classe l'utilise.
#include <SFML/Graphics.hpp>

#include "Game.h"

// Commandes clavier :
//   flèche haut / +  : accélérer (réduit le délai entre deux itérations)
//   flèche bas  / -  : ralentir
//   espace           : pause / reprise
//   échap            : quitter
class GuiMode {
public:
    // cellSize      : taille d'une case en pixels
    // delayMs       : délai entre deux itérations, en millisecondes
    // maxIterations : nombre maximum d'itérations avant arrêt
    GuiMode(int cellSize, int delayMs, int maxIterations);

    // Ouvre la fenêtre et lance la simulation jusqu'à sa fermeture.
    void run(Game& game);

private:
    sf::RenderWindow window;
    int cellSize;
    int delayMs;
    int maxIterations;
    bool paused;

    // Traite les événements : fermeture de la fenêtre et touches du clavier.
    void handleEvents();
    // Dessine la grille dans la fenêtre.
    void draw(const Grid& grid);
    // Affiche la génération, le délai et l'état dans le titre de la fenêtre.
    void updateTitle(const Game& game, bool stable);
};
