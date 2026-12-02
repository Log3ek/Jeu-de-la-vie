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
