#ifndef RISK_HPP
#define RISK_HPP

#include <vector>
#include <random>
#include <memory>

#include "GameState.hpp"

using ArmyCount = uint16_t;
using TerritoryId = uint16_t;
using PlayerId = uint16_t;
using PlayerName = char;

class Map;
class GameRules;

//vetores invertidos, para acessar as coisas de forma mais rapida

/**
 * @class Risk
 * @brief Main class of the game.
 */
class Risk {
    private:

        /**
         * @brief Random number generator
         */
        std::mt19937 _gen;

        GameState _state;                           // owned, copied per thread/simulation
        std::shared_ptr<const Map> _map;            // shared, read-only, non-owning
        std::shared_ptr<const GameRules> _rules;    // shared, read-only, non-owning

    public:
        /**
         * @brief Risk constructor. Initializes the game with a fixed map, fixed rules and the actual state.
         */
        Risk(std::shared_ptr<const Map> map, std::shared_ptr<const GameRules> rules, GameState state);

        const Territory* get_territory(const std::string& name) const;
        const Territory* get_territory(uint16_t territory_id) const;

        const GameState& get_state() const;
        const Map& get_map() const;
        const GameRules& get_rules() const;

        bool place_troops(TerritoryId territory_id, ArmyCount amount);
        bool attack(TerritoryId from_id, TerritoryId to_id);
        bool fortify(TerritoryId from_id, TerritoryId to_id, ArmyCount amount);
        void end_turn();

        /**
         * @brief Resets the random number generator with a specific seed
         * @param seed Seed for the random number generator
         */
        void reseed(uint32_t seed);

        /**
         * @brief Returns true if game is over (complete objetive or 1 player left), else return false
         */
        bool is_game_over() const;

        /**
         * @brief Prints game info to stdout, calling info on all component classes
         */
        void info();

        /**
         * @brief Prints territory info to stdout
         */
        void info_territories();

        ~Risk();
};

#endif
