// =============================================================================
// GridIO.h
// Lecture et écriture des grilles dans des fichiers texte.
// =============================================================================
//
// class GridIO
//   - static Grid read(const std::string& path);
//   - static void write(const Grid& grid, const std::string& path);

#ifndef GRIDIO_H
#define GRIDIO_H

#include <string>
#include "Grid.h"

class GridIO {
public:
    static Grid read(const std::string& path);
    static void write(const Grid& grid, const std::string& path);
};

#endif
