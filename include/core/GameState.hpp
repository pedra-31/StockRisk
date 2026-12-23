#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <vector>
#include "Territory.hpp"

enum class CardType{
    Infantry,
    Cavalry,
    Artillery,
    Joker
};

/**
 * @struct Card
 * @brief 
 */
struct Card{
    CardType type;
    std::vector<uint16_t> card_territory_id;
};


/**
 * @struct Player
 * @brief 
 */
struct Player{
    char name; 
    std::vector<Card> cards;
    std::vector<uint16_t> territories_id;
    unsigned int progressive_bonus;
};


/**
 * @class GameState
 * @brief 
 */
class GameState {
    private:
        std::vector<Territory> _territories;
        int _current_player;
        int _turn;

        //inverted indexes
        std::vector<uint16_t> _frozed_territories;
        std::vector<uint16_t> _blocked_territories;
        std::vector<Player> _players;
};

#endif