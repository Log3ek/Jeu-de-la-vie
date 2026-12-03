// =============================================================================
// CellState.h
// Classe abstraite mère de la hiérarchie des états d'une cellule.
// Pas de .cpp : la classe n'a que des méthodes virtuelles pures.
// =============================================================================
//
// class CellState  (abstraite)
//   - virtual bool isAlive() const = 0;
//       -> indique si l'état correspond à une cellule vivante
//   - virtual const CellState& next(bool shouldLive) const = 0;
//       -> renvoie l'état suivant en fonction du verdict de la règle
//   - virtual ~CellState() = default;

// Empêche que ce fichier soit inclus deux fois dans la même compilation.
#pragma once

class CellState {
public:
    // Destructeur virtuel : indispensable dans une classe mère polymorphe,
    // pour que le bon destructeur soit appelé via un pointeur CellState*.
    virtual ~CellState() = default;

    // Méthode virtuelle pure (= 0) : pas de code ici, chaque classe fille
    // donne sa propre réponse. Cela rend CellState abstraite.
    virtual bool isAlive() const = 0;

    // Méthode virtuelle pure : chaque état décide lui-même de l'état suivant,
    // à partir du verdict de la règle (shouldLive).
    virtual const CellState& next(bool shouldLive) const = 0;
};
