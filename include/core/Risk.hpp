#ifndef RISK_HPP
#define RISK_HPP

#include <vector>
#include <map>
#include <string>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <random>
#include <memory>

class Territory;

class GameState;
class GameRules;
class Map;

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

        std::shared_ptr<const Map> _map;            // shared, read-only, non-owning
        std::shared_ptr<const GameRules> _rules;    // shared, read-only, non-owning
        GameRules _state;                           // owned, copied per thread/simulation

    public:
        /**
         * @brief Risk constructor. Initializes the game with the specified number of players.
         */
        Risk(int num_players);

        Risk(const Map* map, const GameRules* rules, GameState state)
        : _map(map), _rules(rules), _state(std::move(state)) {}

        // Builder helpers. Read information from file path.
        void read_territories(const std::string& path, unsigned int num_players);
        void read_borders(const std::string& path);
        void read_continents(const std::string& path);

        // Getters
        Player* get_player(char name);
        unsigned int get_num_players();
        std::vector<char> get_player_order() const;

        Territory* get_territory(const std::string& name);
        Territory* get_territory(uint16_t territory_id);

        /**
         * @brief Transfers ownership of a territory (used for real players); troop count is set to 1
         * @param attacker Pointer to the attacking player
         * @param defender_territory Pointer to the territory where the battle took place
         */
        void receive_territory(Player* attacker, Territory* defender_territory);

        /**
         * @brief Prints game info to stdout, calling info on all component classes
         */
        void info();

        /**
         * @brief Prints territory info to stdout
         */
        void info_territories();

        /**
         * @brief Resets the random number generator with a specific seed
         * @param seed Seed for the random number generator
         */
        void restart_gen(uint32_t seed);

        /**
         * @brief Resets the random number generator
         */
        void restart_gen();

        /**
         * @brief Calculates the victory points of a player.
         *
         * @param player Player identifier.
         * @return Calculated victory points.
         */
        unsigned int calculate_victory_points(char player);

        /**
         * @brief Removes players who no longer own any territories.
         *
         * Checks the current state of players and eliminates those
         * who control no territories.
         */
        void check_players();

        ~Risk();
};

#endif
