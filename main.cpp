// =============================================================================
// main.cpp
// Point d'entrée : lecture des arguments, choix du mode, tests unitaires.
// =============================================================================
//
// Fonctions :
//
// - int main(int argc, char* argv[]);
//     -> lit les arguments : chemin du fichier, mode (console ou graphique), n
//     -> charge la grille avec GridIO::read (affiche l'erreur si exception)
//     -> crée le jeu : Game game(grid, std::make_unique<ConwayRule>());
//     -> lance runConsole(...) ou GuiMode::run(game)
//
// - void runConsole(Game& game, const std::string& inputPath, int n);
//     -> crée le dossier <nom_du_fichier>_out
//     -> répète n fois : game.step() puis GridIO::write(...)
//     -> s'arrête plus tôt si la grille est stable
//
// - bool testGrid(const Grid& initial, const Grid& expected, int iterations);
//     -> test unitaire : fait évoluer la grille 'iterations' fois et vérifie
//        qu'elle est égale à la grille attendue
//
// - void runTests();
//     -> appelle testGrid sur quelques cas connus (bloc stable, clignotant,
//        planeur) et affiche le résultat

// Bibliothèque standard.
#include <filesystem>  // création du dossier de sortie
#include <iostream>    // affichage console
#include <memory>      // std::make_unique
#include <stdexcept>   // exceptions
#include <string>
#include <vector>

// Classes du projet.
#include "AliveState.h"
#include "ConwayRule.h"
#include "Game.h"
#include "Grid.h"
#include "GridIO.h"
#include "GuiMode.h"

// Raccourci pour ne pas écrire std::filesystem partout.
namespace fs = std::filesystem;

// Espace de noms anonyme : ces fonctions ne sont visibles que dans main.cpp.
namespace {

// Valeurs par défaut quand l'utilisateur ne les précise pas.
const int DEFAULT_ITERATIONS = 100;
const int DEFAULT_DELAY_MS = 100;
const int DEFAULT_CELL_SIZE = 10;
const int GUI_MAX_ITERATIONS = 10000;

// Affiche la façon de lancer le programme.
void printUsage(const char* program) {
    std::cerr << "Utilisation :\n"
              << "  " << program << " <fichier> --console [n]   (n itérations, "
              << DEFAULT_ITERATIONS << " par défaut)\n"
              << "  " << program << " <fichier> --gui [delai_ms] (" << DEFAULT_DELAY_MS
              << " ms par défaut)\n"
              << "  " << program << " --test                     (tests unitaires)\n";
}

// Convertit un argument texte en entier strictement positif.
// Lève std::invalid_argument si le texte n'est pas un entier positif.
int parsePositiveInt(const std::string& text, const std::string& name) {
    std::size_t end = 0;
    int value = 0;
    try {
        // std::stoi indique dans "end" jusqu'où il a pu lire.
        value = std::stoi(text, &end);
    } catch (const std::exception&) {
        throw std::invalid_argument(name + " doit être un entier : '" + text + "'");
    }
    // On refuse "12abc" (lecture incomplète) et les valeurs nulles ou négatives.
    if (end != text.size() || value <= 0) {
        throw std::invalid_argument(name + " doit être un entier positif : '" + text + "'");
    }
    return value;
}

void runConsole(Game& game, const std::string& inputPath, int iterations) {
    // Le dossier de sortie s'appelle <nom_du_fichier>_out et se trouve à côté
    // du fichier d'entrée. Exemple : exemples/planeur.txt -> exemples/planeur_out
    fs::path input(inputPath);
    fs::path outputDir = input.parent_path() / (input.stem().string() + "_out");
    fs::create_directories(outputDir);

    for (int i = 1; i <= iterations; ++i) {
        // On calcule une génération...
        bool changed = game.step();
        // ...et on l'écrit dans son propre fichier.
        fs::path file = outputDir / ("iteration_" + std::to_string(i) + ".txt");
        GridIO::write(game.getGrid(), file.string());

        // Si la grille n'a pas changé, l'automate n'évolue plus : on arrête.
        if (!changed) {
            std::cout << "Automate stable à l'itération " << i << ".\n";
            break;
        }
    }
    std::cout << game.getGeneration() << " itération(s) écrite(s) dans "
              << outputDir.string() << "\n";
}

// Fonction utilitaire pour les tests : construit une grille à partir de
// lignes de '0' et de '1', plus lisible qu'un appel à setState par cellule.
Grid makeGrid(const std::vector<std::string>& lines) {
    Grid grid(static_cast<int>(lines.size()), static_cast<int>(lines[0].size()));
    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (lines[r][c] == '1') {
                grid.getCell(r, c).setState(AliveState::instance());
            }
        }
    }
    return grid;
}

bool testGrid(const Grid& initial, const Grid& expected, int iterations) {
    // On crée un jeu à partir de la grille initiale...
    Game game(initial, std::make_unique<ConwayRule>());
    // ...on le fait évoluer le nombre d'itérations demandé...
    for (int i = 0; i < iterations; ++i) {
        game.step();
    }
    // ...et on compare le résultat à la grille attendue.
    return game.getGrid() == expected;
}

int runTests() {
    // Un cas de test : un nom, une grille de départ, la grille attendue
    // et le nombre d'itérations.
    struct TestCase {
        std::string name;
        Grid initial;
        Grid expected;
        int iterations;
    };

    // Clignotant : alterne entre horizontal et vertical (période 2).
    Grid blinkerH = makeGrid({"00000", "00000", "01110", "00000", "00000"});
    Grid blinkerV = makeGrid({"00000", "00100", "00100", "00100", "00000"});

    // Planeur : se décale d'une case en diagonale toutes les 4 itérations.
    Grid glider = makeGrid({"001000", "000100", "011100", "000000", "000000", "000000"});
    Grid gliderMoved = makeGrid({"000000", "000100", "000010", "001110", "000000", "000000"});

    std::vector<TestCase> tests = {
        // Un carré 2 x 2 ne change jamais.
        {"bloc stable", makeGrid({"0000", "0110", "0110", "0000"}),
         makeGrid({"0000", "0110", "0110", "0000"}), 5},
        // Une cellule seule meurt d'isolement.
        {"cellule isolée qui meurt", makeGrid({"000", "010", "000"}),
         makeGrid({"000", "000", "000"}), 1},
        {"clignotant après 1 itération", blinkerH, blinkerV, 1},
        {"clignotant après 2 itérations", blinkerH, blinkerH, 2},
        {"planeur après 4 itérations", glider, gliderMoved, 4},
    };

    // On lance chaque test et on compte les échecs.
    int failures = 0;
    for (const TestCase& test : tests) {
        bool ok = testGrid(test.initial, test.expected, test.iterations);
        std::cout << (ok ? "[OK]    " : "[ECHEC] ") << test.name << "\n";
        if (!ok) {
            ++failures;
        }
    }
    std::cout << (tests.size() - failures) << "/" << tests.size() << " tests réussis\n";
    return failures;
}

}  // namespace

int main(int argc, char* argv[]) {
    // Toute erreur (fichier invalide, argument incorrect...) remonte sous forme
    // d'exception : on l'attrape ici pour afficher un message clair.
    try {
        // Mode test : ./jeu_de_la_vie --test
        if (argc >= 2 && std::string(argv[1]) == "--test") {
            return runTests() == 0 ? 0 : 1;
        }
        // Mauvais nombre d'arguments : on affiche l'aide.
        if (argc < 2 || argc > 4) {
            printUsage(argv[0]);
            return 1;
        }

        // 1. Lecture des arguments : fichier puis mode (graphique par défaut).
        std::string path = argv[1];
        std::string mode = (argc >= 3) ? argv[2] : "--gui";

        // 2. Chargement de la grille depuis le fichier.
        Grid grid = GridIO::read(path);

        // 3. Création du jeu avec la règle de Conway (injection de dépendance).
        Game game(grid, std::make_unique<ConwayRule>());

        // 4. Lancement du mode demandé.
        if (mode == "--console") {
            int iterations = (argc == 4) ? parsePositiveInt(argv[3], "n") : DEFAULT_ITERATIONS;
            runConsole(game, path, iterations);
        } else if (mode == "--gui") {
            int delay = (argc == 4) ? parsePositiveInt(argv[3], "delai_ms") : DEFAULT_DELAY_MS;
            GuiMode gui(DEFAULT_CELL_SIZE, delay, GUI_MAX_ITERATIONS);
            gui.run(game);
        } else {
            printUsage(argv[0]);
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
