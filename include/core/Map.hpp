// topologia do grafo -- vector de index dos territorios
// Ler mapa, preferencialmente de um json
// os nomes dos territorios (std::string) foram removidos de Territory para deixar a copia do GameState mais rapida. 
// Eles devem ficar aqui em Map, indexados por TerritoryId (0, 1, 2, ... n-1)
// Olha include/core/Types.hpp para entender como usar TerritoryId