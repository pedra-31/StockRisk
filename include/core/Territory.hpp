#ifndef TERRITORY_HPP
#define TERRITORY_HPP

#include <string>
#include <iostream>
#include <cstdint>

enum class TerritoryStatus {
    Normal,
    Frozen,
    Blocked
};

/**
 * @class Territory
 * @brief Auxiliary class designed to represent map vertices
 */
class Territory {
    private:

        uint16_t _territory_id;
        std::string _name;
        char _player;
        unsigned int _num_troops;
        TerritoryStatus _status;

    public:

        /**
         * @brief Territory constructor
         */
        Territory(uint16_t territory_id, std::string name, char player, unsigned int troops);

        // Getters
        uint16_t get_id() const;
        std::string get_name() const;
        char get_player() const;
        unsigned int get_num_troops() const;

        // Setters
        void set_player(char new_player);
        void set_troops(unsigned int number);

        /**
         * @brief Prints the vertex status to stdout
         */
        void info() const;

        /**
         * @brief Overloaded +=. Adds to the number of troops stationed on the vertex
         */
        Territory& operator+=(unsigned int x);

        /**
         * @brief Overloaded -=. Subtracts from the number of troops stationed on the vertex
         * Throws an exception
         */
        Territory& operator-=(unsigned int x);

};

#endif
