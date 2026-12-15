#ifndef CONTINENT_HPP
#define CONTINENT_HPP
#include <cstdint>
#include <vector>
#include <algorithm>
#include <string>
#include <iostream>

class Player;

/**
 * @class Continent
 * @brief Auxiliary class designed to represent the continents on the map
 */
class Continent {
    private:
        /**
         * @brief Name of the continent
         */
        std::string _name;
        /**
         * @brief Value of how many conquest points the continent is worth
         */
        unsigned int _conquest_points;
        /**
         * @brief List of vertices (territory IDs) that belong to the continent
         */
        std::vector<uint16_t> _vertices;

    public:

        /**
         * @brief Constructor
         */
        Continent(std::string name, unsigned int conquest_points, std::vector<uint16_t> vertices);

        // Getters
        unsigned int get_conquest_points() const;
        const std::vector<uint16_t>& get_vertices() const;
        const std::string& get_name() const;

        /**
         * @brief Checks whether a player owns all territories in the continent
         * @return true if the player owns all territories, false otherwise
         */
        bool owns_continent(Player* player) const;

        /**
         * @brief Prints class information to stdout
         */
        void info();
};

#endif
