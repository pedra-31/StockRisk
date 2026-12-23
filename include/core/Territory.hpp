#ifndef TERRITORY_HPP
#define TERRITORY_HPP

#include <string>
#include <iostream>
#include <cstdint>

enum class TerritoryStatus {
    Normal,
    Frozen,
    Blocked,
    Unknown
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
        bool _is_capital;

    public:

        /**
         * @brief Territory constructor
         */
        Territory(
            uint16_t territory_id, 
            std::string name, 
            char player, 
            unsigned int troops, 
            TerritoryStatus status, 
            bool is_capital
        );

        // Getters
        uint16_t get_id() const;
        std::string get_name() const;
        char get_player() const;
        unsigned int get_num_troops() const;
        TerritoryStatus get_status() const;
        bool get_is_capital() const;

        // Setters
        void set_player(char new_player);
        void set_troops(unsigned int number);
        void set_status(TerritoryStatus new_status);
        void set_capital(bool new_value);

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
