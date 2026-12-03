// =============================================================================
// GridIO.h
// Lecture et écriture des grilles dans des fichiers texte.
// =============================================================================
//
// class GridIO
//   - static Grid read(const std::string& path);
//   - static void write(const Grid& grid, const std::string& path);

#pragma once

// std::string pour les chemins de fichiers.
#include <string>

#include "Grid.h"

class GridIO {
public:
    // Méthodes statiques : on les appelle sans créer d'objet,
    // par exemple GridIO::read("grille.txt").

    // Lit une grille depuis un fichier.
    // Lève std::runtime_error si le fichier est introuvable ou mal formé.
    static Grid read(const std::string& path);

    // Écrit une grille dans un fichier, au même format qu'en entrée.
    // Lève std::runtime_error si le fichier ne peut pas être créé.
    static void write(const Grid& grid, const std::string& path);
};
