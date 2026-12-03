// =============================================================================
// GridIO.cpp
// Implémentation de GridIO.
// =============================================================================
//
// - GridIO::read(const std::string& path)
//     -> 1re ligne : nombre de lignes et de colonnes
//     -> puis la matrice de 0 (mort) et 1 (vivant)
//     -> lève une exception si le fichier est introuvable, si les dimensions
//        sont incohérentes ou si une valeur n'est ni 0 ni 1
// - GridIO::write(const Grid& grid, const std::string& path)
//     -> écrit la grille au même format que le fichier d'entrée

#include "GridIO.h"

// Lecture et écriture de fichiers.
#include <fstream>
// Découpage d'une ligne en valeurs.
#include <sstream>
// Pour std::runtime_error.
#include <stdexcept>

// Pour donner aux cellules lues l'état vivant ou mort.
#include "AliveState.h"
#include "DeadState.h"

// Espace de noms anonyme : ces fonctions utilitaires ne sont visibles
// que dans ce fichier.
namespace {

// Vrai si la ligne ne contient que des espaces, tabulations ou retours chariot.
bool isBlank(const std::string& line) {
    return line.find_first_not_of(" \t\r") == std::string::npos;
}

// Construit un message d'erreur qui indique le fichier et le numéro de ligne.
std::runtime_error formatError(const std::string& path, int lineNumber,
                               const std::string& message) {
    return std::runtime_error(path + ", ligne " + std::to_string(lineNumber)
                              + " : " + message);
}

}  // namespace

Grid GridIO::read(const std::string& path) {
    // Ouverture du fichier ; erreur s'il n'existe pas ou n'est pas lisible.
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("impossible d'ouvrir le fichier '" + path + "'");
    }

    std::string line;
    int lineNumber = 0;

    // Étape 1 : on cherche la première ligne non vide, qui contient les
    // dimensions de la grille.
    do {
        if (!std::getline(in, line)) {
            throw std::runtime_error(path + " : fichier vide");
        }
        ++lineNumber;
    } while (isBlank(line));

    // Étape 2 : on lit exactement deux entiers, rien de plus.
    int rows = 0;
    int cols = 0;
    std::istringstream header(line);
    std::string extra;
    if (!(header >> rows >> cols) || (header >> extra)) {
        throw formatError(path, lineNumber,
                          "attendu deux entiers \"<lignes> <colonnes>\"");
    }
    if (rows <= 0 || cols <= 0) {
        throw formatError(path, lineNumber, "les dimensions doivent être positives");
    }

    // Étape 3 : on crée la grille (toutes les cellules sont mortes au départ).
    Grid grid(rows, cols);

    // Étape 4 : on lit les lignes de la matrice une par une.
    int r = 0;
    while (r < rows && std::getline(in, line)) {
        ++lineNumber;
        // On tolère les lignes vides entre les lignes de la grille.
        if (isBlank(line)) {
            continue;
        }
        // On découpe la ligne en valeurs séparées par des espaces.
        std::istringstream values(line);
        std::string token;
        int c = 0;
        while (values >> token) {
            // Trop de valeurs sur cette ligne.
            if (c >= cols) {
                throw formatError(path, lineNumber,
                                  "plus de " + std::to_string(cols) + " valeurs");
            }
            // Chaque valeur doit être 0 (mort) ou 1 (vivant).
            if (token == "1") {
                grid.getCell(r, c).setState(AliveState::instance());
            } else if (token == "0") {
                grid.getCell(r, c).setState(DeadState::instance());
            } else {
                throw formatError(path, lineNumber,
                                  "valeur '" + token + "' invalide (0 ou 1 attendu)");
            }
            ++c;
        }
        // Pas assez de valeurs sur cette ligne.
        if (c != cols) {
            throw formatError(path, lineNumber,
                              std::to_string(c) + " valeurs au lieu de "
                              + std::to_string(cols));
        }
        ++r;
    }
    // Le fichier s'est terminé avant d'avoir lu toutes les lignes annoncées.
    if (r != rows) {
        throw std::runtime_error(path + " : " + std::to_string(r)
                                 + " lignes de grille au lieu de "
                                 + std::to_string(rows));
    }

    // Étape 5 : rien d'autre ne doit suivre la grille (hors lignes vides).
    while (std::getline(in, line)) {
        ++lineNumber;
        if (!isBlank(line)) {
            throw formatError(path, lineNumber, "données en trop après la grille");
        }
    }

    return grid;
}

void GridIO::write(const Grid& grid, const std::string& path) {
    // Création (ou écrasement) du fichier de sortie.
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("impossible de créer le fichier '" + path + "'");
    }

    // Première ligne : les dimensions.
    out << grid.getRows() << ' ' << grid.getCols() << '\n';
    // Puis une ligne par ligne de la grille, valeurs séparées par un espace.
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (c > 0) {
                out << ' ';
            }
            out << (grid.getCell(r, c).isAlive() ? '1' : '0');
        }
        out << '\n';
    }

    // On vérifie que l'écriture s'est bien passée (disque plein, etc.).
    if (!out) {
        throw std::runtime_error("erreur d'écriture dans '" + path + "'");
    }
}
