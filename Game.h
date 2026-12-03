// =============================================================================
// Game.h
// Le moteur de la simulation.
// =============================================================================
//
// class Game
//   - attributs privés : Grid grid, Grid buffer, std::unique_ptr<Rule> rule,
//                        int generation
//   - Game(const Grid& initial, std::unique_ptr<Rule> rule);
//   - bool step();
//       -> calcule la génération suivante, renvoie false si rien n'a changé
//   - const Grid& getGrid() const;
//   - int getGeneration() const;

#pragma once

// std::unique_ptr pour posséder la règle.
#include <memory>

#include "Grid.h"
#include "Rule.h"

class Game {
public:
    // Crée le jeu à partir de la grille initiale et d'une règle.
    // La règle est fournie de l'extérieur (injection de dépendance) :
    // Game ne connaît que la classe abstraite Rule, pas ConwayRule.
    Game(const Grid& initial, std::unique_ptr<Rule> rule);

    // Calcule la génération suivante.
    // Renvoie false si la grille n'a pas changé (automate stable).
    bool step();

    // Accès en lecture seule à la génération courante.
    const Grid& getGrid() const;

    // Nombre de générations calculées depuis le début.
    int getGeneration() const;

private:
    // Génération courante.
    Grid grid;
    // Grille de travail dans laquelle on calcule la génération suivante.
    // Sans elle, une cellule déjà mise à jour fausserait le calcul de ses voisines.
    Grid buffer;
    // La règle appartient au jeu : unique_ptr la détruit automatiquement.
    std::unique_ptr<Rule> rule;
    int generation;
};
