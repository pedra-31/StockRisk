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

std::ostream& operator<<(std::ostream& os, TerritoryStatus status);

using ArmyCount = uint16_t;
using TerritoryId = uint16_t;
using PlayerId = uint16_t;
using PlayerName = char;

/**
 * @class Territory
 * @brief Auxiliary class designed to represent map vertices
 */
class Territory {
    private:

        TerritoryId _territory_id;
        std::string _name;
        PlayerId _player;
        ArmyCount _num_troops;
        TerritoryStatus _status;
        bool _is_capital;

    public:

        /**
         * @brief Territory constructor
         */
        Territory(
            TerritoryId territory_id, 
            std::string name, 
            PlayerId player, 
            ArmyCount num_troops, 
            TerritoryStatus status, 
            bool is_capital
        );

        // Getters
        TerritoryId get_id() const;
        std::string get_name() const;
        PlayerId get_player() const;
        ArmyCount get_num_troops() const;
        TerritoryStatus get_status() const;
        bool get_is_capital() const;

        // Setters
        void set_player(PlayerId new_player);
        void set_troops(ArmyCount number);
        void set_status(TerritoryStatus new_status);
        void set_capital(bool new_value);

        /**
         * @brief Prints the vertex status to stdout
         */
        void info() const;

        /**
         * @brief Overloaded +=. Adds to the number of troops stationed on the vertex
         */
        Territory& operator+=(ArmyCount x);

        /**
         * @brief Overloaded -=. Subtracts from the number of troops stationed on the vertex
         * Throws an exception
         */
        Territory& operator-=(ArmyCount x);

};

#endif
