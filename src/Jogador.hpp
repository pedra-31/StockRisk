#ifndef PLAYER_HPP
#define PLAYER_HPP
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <random>

class Territory;
class Border;

/**
 * @class Player
 * @brief Auxiliary class designed to represent a Risk player
 */
class Player {
    private:
        /**
         * @brief Player name
         */
        char _name;
        /**
         * @brief Vector of cards owned by the player
         */
        std::vector<char> _cards;
        /**
         * @brief Vector of territories owned by the player
         */
        std::vector<Territory> _territories;
        /**
         * @brief Counter of rounds in which the player has traded cards
         */
        unsigned int _card_round;

        /**
         * @brief Random number generator
         */
        std::mt19937 _gen;

    public:
        /**
         * @brief Player constructor
         * @param name Player name
         */
        Player(char name);

        // Getters
        /**
         * @brief Returns the name of the player (this)
         * @return Player name
         */
        char get_name() const;

        /**
         * @brief Returns the number of cards the player (this) currently owns
         * @return Number of cards
         */
        unsigned int get_num_cards() const;

        /**
         * @brief Calculates the total number of stationed troops a player has across all territories
         * @return Number of stationed troops
         */
        unsigned int get_num_troops() const;

        /**
         * @brief Returns the list of territory IDs owned by the player
         * @return A vector containing the territory IDs
         */
        const std::vector<uint16_t> get_territory_ids() const;

        /**
         * @brief Returns the list of territory names owned by the player
         * @return A vector containing the territory names
         */
        const std::vector<std::string> get_territory_names() const;

        /**
         * @brief Finds the territory in the territories vector and returns it
         * @param territory_id Territory ID
         * @return Pointer to Territory
         */
        Territory* get_territory(uint16_t territory_id);

        /**
         * @brief Finds the territory in the territories vector and returns it
         * @param territory_name Territory name to find
         * @return Pointer to Territory
         */
        Territory* get_territory(const std::string& territory_name);

        /**
         * @brief Adds a territory to the player's territory list
         * Throws an exception if this territory already exists for the player
         * @param territory Territory object to add
         */
        void add_territory(Territory territory);

        /**
         * @brief Removes a territory from the player's territory list
         * Throws an exception if it does not exist
         * @return Removed Territory object
         */
        Territory remove_territory(uint16_t territory_id);

        /**
         * @brief Sets the number of cards to the given parameter
         * @param num_cards Number of cards to set
         */
        void set_cards(unsigned int num_cards);

        /**
         * @brief Removes a given number of cards
         * @param n Number of cards to remove
         */
        void remove_cards(unsigned int n);

        /**
         * @brief Auxiliary function to remove cards of a specific type
         * @param type Type of card to remove
         * @param qty Quantity of cards of that type to remove
         */
        void remove_cards(char type, int qty);

        /**
         * @brief Draws a random card for the player and appends it to the cards vector
         */
        void draw_card();

        /**
         * @brief If trading cards is possible: returns the number of troops and increments _card_round
         * Returns 0 if trading is not possible
         */
        unsigned int trade_cards();

        /**
         * @brief Prints player info and calls info on owned territories
         */
        void info();

        /**
         * @brief Prints info for territories owned by the player
         */
        void info_territories();

        /**
         * @brief Calculates the number of troops a player receives for the round / trades cards
         * @return Number of troops
         */
        unsigned int get_troops();

        /**
         * @brief Places player troops in the territory
         * @param territory_id ID of the territory where troops will be placed
         * @param quantity Number of troops to place
         */
        void place_troops(uint16_t territory_id, unsigned int quantity);

        /**
         * @brief Places player troops in the territory
         * @param territory_name Name of the territory where troops will be placed
         * @param quantity Number of troops to place
         */
        void place_troops(const std::string& territory_name, unsigned int quantity);
};

#endif
