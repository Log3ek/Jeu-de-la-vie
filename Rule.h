// =============================================================================
// Rule.h
// Classe abstraite mère de la hiérarchie des règles de calcul
// (indépendante de CellState). Pour changer de règle : créer une nouvelle
// classe qui hérite de Rule.
// Pas de .cpp : la classe n'a que des méthodes virtuelles pures.
// =============================================================================
//
// class Rule  (abstraite)
//   - virtual bool shouldLive(bool alive, int aliveNeighbors) const = 0;
//       -> dit si la cellule doit être vivante à la génération suivante
//   - virtual ~Rule() = default;

#pragma once

class Rule {
public:
    // Destructeur virtuel : Game détruit la règle via un pointeur Rule*,
    // il faut donc que le destructeur de la classe fille soit appelé.
    virtual ~Rule() = default;

    // Méthode virtuelle pure : chaque règle concrète donne sa propre formule.
    // alive          : la cellule est-elle vivante actuellement ?
    // aliveNeighbors : nombre de voisines vivantes (de 0 à 8)
    virtual bool shouldLive(bool alive, int aliveNeighbors) const = 0;
};
