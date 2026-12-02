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

int main (){
  
  return 0;
}
