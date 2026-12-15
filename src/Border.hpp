#ifndef BORDER_HPP
#define BORDER_HPP
#include <cstdint>
#include <iostream>

/**
 * @class Border
 * @brief Auxiliary class designed to represent edges between 2 territories on the map
 */
class Border {
    private:
        uint16_t _v1;
        uint16_t _v2;

    public:
        /**
         * @brief Border constructor
         * @param v1_id ID of vertex 1
         * @param v2_id ID of vertex 2
         */
        Border(uint16_t v1_id, uint16_t v2_id);

        // Getters
        uint16_t get_v1() const;
        uint16_t get_v2() const;

        /**
         * @brief Checks whether an edge contains a territory with ID territory_id
         * @param territory_id ID of the territory to search for
         * @return true if it contains it / false otherwise
         */
        bool has_territory(uint16_t territory_id) const;

        /**
         * @brief Checks whether two territory IDs are adjacent to each other
         * @param id1 First territory ID to check
         * @param id2 Second territory ID to check
         * @return true if adjacent / false otherwise
         */
        bool has_adjacency(uint16_t id1, uint16_t id2) const;

        /**
         * @brief Prints class information to stdout
         */
        void info();

        bool operator==(const Border& other) const;
};

#endif
