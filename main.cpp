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

#include <iostream>
#include <memory>
#include <filesystem>
#include "GridIO.h"
#include "Game.h"
#include "ConwayRule.h"
#include "GuiMode.h"

void runConsole(Game& game, const std::string& inputPath, int n) {
    std::filesystem::path input(inputPath);
    std::filesystem::path out = input.parent_path() /
        (input.stem().string() + "_out");
    std::filesystem::create_directories(out);

    for (int i = 1; i <= n; ++i) {
        if (!game.step()) {
            std::cout << "Grille stable à la génération " << game.getGeneration() << "\n";
            break;
        }
        std::filesystem::path file = out / ("generation_" + std::to_string(game.getGeneration()) + ".txt");
        GridIO::write(game.getGrid(), file.string());
    }
}

bool testGrid(const Grid& initial, const Grid& expected, int iterations) {
    Game game(initial, std::make_unique<ConwayRule>());
    for (int i = 0; i < iterations; ++i)
        game.step();
    return game.getGrid() == expected;
}

void runTests() {
    // Bloc stable
    Grid block(4, 4);
    block.getCell(1, 1).setState(AliveState::instance());
    block.getCell(1, 2).setState(AliveState::instance());
    block.getCell(2, 1).setState(AliveState::instance());
    block.getCell(2, 2).setState(AliveState::instance());
    std::cout << "Bloc stable : " << (testGrid(block, block, 5) ? "OK" : "ECHEC") << '\n';

    // Clignotant horizontal puis vertical
    Grid blink(5, 5);
    blink.getCell(2, 1).setState(AliveState::instance());
    blink.getCell(2, 2).setState(AliveState::instance());
    blink.getCell(2, 3).setState(AliveState::instance());
    Grid blinkVertical(5, 5);
    blinkVertical.getCell(1, 2).setState(AliveState::instance());
    blinkVertical.getCell(2, 2).setState(AliveState::instance());
    blinkVertical.getCell(3, 2).setState(AliveState::instance());
    std::cout << "Clignotant : " << (testGrid(blink, blinkVertical, 1) ? "OK" : "ECHEC") << '\n';

    // Planeur après quatre générations
    Grid glider(5, 5);
    glider.getCell(0, 1).setState(AliveState::instance());
    glider.getCell(1, 2).setState(AliveState::instance());
    glider.getCell(2, 0).setState(AliveState::instance());
    glider.getCell(2, 1).setState(AliveState::instance());
    glider.getCell(2, 2).setState(AliveState::instance());
    Grid gliderMoved(5, 5);
    gliderMoved.getCell(1, 2).setState(AliveState::instance());
    gliderMoved.getCell(2, 3).setState(AliveState::instance());
    gliderMoved.getCell(3, 1).setState(AliveState::instance());
    gliderMoved.getCell(3, 2).setState(AliveState::instance());
    gliderMoved.getCell(3, 3).setState(AliveState::instance());
    std::cout << "Planeur : " << (testGrid(glider, gliderMoved, 4) ? "OK" : "ECHEC") << '\n';
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--tests") {
        runTests();
        return 0;
    }

    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <fichier> [console|gui] [iterations]\n";
        return 1;
    }

    try {
        std::string inputPath = argv[1];
        std::string mode = argc >= 3 ? argv[2] : "console";
        int iterations = argc >= 4 ? std::stoi(argv[3]) : 100;
        if (iterations < 0) throw std::invalid_argument("Le nombre d'iterations doit etre positif.");

        Grid grid = GridIO::read(inputPath);
        Game game(grid, std::make_unique<ConwayRule>());

        if (mode == "gui") {
            GuiMode gui(10, 100, iterations);
            gui.run(game);
        } else if (mode == "console") {
            runConsole(game, inputPath, iterations);
        } else {
            throw std::invalid_argument("Mode inconnu. Utilisez 'console' ou 'gui'.");
        }
    } catch (const std::exception& error) {
        std::cerr << "Erreur : " << error.what() << '\n';
        return 1;
    }
    return 0;
}
