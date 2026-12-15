#ifndef RISK_HPP
#define RISK_HPP

#include <vector>
#include <map>
#include <string>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <random>

class Territory;
class Border;
class Continent;
class Player;

/**
 * @class Risk
 * @brief Main class of the game. Manages game state and Monte Carlo simulation operations.
 */
class Risk {
    private:

        /**
         * @brief Random number generator
         */
        std::mt19937 _gen;

        /**
         * @brief Vector containing the continents and their territory IDs
         */
        std::vector<Continent> _continents;

        /**
         * @brief Vector containing all players
         */
        std::vector<Player> _players;

        /**
         * @brief Vector containing all borders (edges) (undirected graph)
         */
        std::vector<Border> _borders;

    public:
        /**
         * @brief Risk constructor. Initializes the game with the specified number of players.
         */
        Risk(int num_players);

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
         * @brief Finds all territory IDs adjacent to the given territory
         * @param territory_id Territory ID to search for adjacent territories
         * @return Returns the list of adjacent territory IDs
         */
        std::vector<uint16_t> get_adjacent_territory_ids(uint16_t territory_id);

        /**
         * @brief Returns the list of territory IDs that border enemy territories
         * @param player Player identifier for the action
         * @return Returns the list of territory IDs
         */
        std::vector<uint16_t> get_adjacent_enemy_territory_ids(char player);

        /**
         * @brief Returns the list of borders that may be interesting for an attack
         * @param player Player identifier to find those borders
         * @return Returns the list of Border objects
         */
        std::vector<Border> get_interesting_borders(char player);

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
         * @brief Randomly chooses positions to place troops.
         *
         * Simulates the troop placement phase of a player,
         * making valid random choices according to the game state.
         *
         * @param player Player identifier.
         */
        void simulate_place_troops(char player);

        /**
         * @brief Randomly chooses a border to attack.
         *
         * Selects and evaluates a possible attack for the player, returning
         * the chosen border if the attack is executed. If no attack
         * is made, returns an invalid border.
         *
         * @param player Player identifier.
         * @return Border chosen for the attack, or an invalid border if no attack occurs.
         */
        Border simulate_attack_border(char player);

        /**
         * @brief Simulates an attack by a player.
         *
         * Executes the full attack logic for the player, including
         * border selection and combat resolution.
         *
         * @param player Player identifier.
         */
        void simulate_attack(char player);

        /**
         * @brief Simulates multiple consecutive attacks by a player.
         *
         * Performs a sequence of attacks while attack conditions are met.
         *
         * @param player Player identifier.
         */
        void simulate_multi_attacks(char player);

        /**
         * @brief Simulates troop repositioning for a player.
         *
         * Moves troops between the player's territories after the attack phase.
         *
         * @param player Player identifier.
         */
        void simulate_reposition(char player);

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
