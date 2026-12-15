#include "Continente.hpp"
#include "Jogador.hpp"

Continent::Continent(std::string name, unsigned int conquest_points, std::vector<uint16_t> vertices):
    _name(name),
    _conquest_points(conquest_points),
    _vertices(vertices) {
}

unsigned int Continent::get_conquest_points() const {
    return _conquest_points;
}

const std::vector<uint16_t>& Continent::get_vertices() const {
    return _vertices;
}

const std::string& Continent::get_name() const {
    return _name;
}

bool Continent::owns_continent(Player* player) const {
    const std::vector<uint16_t>& player_territories = player->get_territory_ids();
    // Count how many vertices of the continent appear in player_territories
    unsigned int count = 0;

    for (auto continent_id : _vertices) {
        if (std::find(player_territories.begin(), player_territories.end(), continent_id) != player_territories.end()) {
            count++;
        }
    }

    // True if ALL vertices of the continent are in player_territories
    return count == _vertices.size();
}

void Continent::info() {
    std::cout << "Name: " << _name << " Conquest points: " << _conquest_points << "\n"
              << "Vertices: ";
    for (int id : _vertices) {
        std::cout << id << " ";
    }
    std::cout << "\n\n";
}
