#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <vector>
#include "Territory.hpp"

using ArmyCount = uint16_t;
using TerritoryId = uint16_t;
using PlayerName = char;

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
    std::vector<TerritoryId> card_territory_id;
};


/**
 * @struct Player
 * @brief 
 */
struct Player{
    PlayerName name; 
    std::vector<Card> cards;
    std::vector<TerritoryId> territories_id;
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
        std::vector<TerritoryId> _frozed_territories;
        std::vector<TerritoryId> _blocked_territories;
        std::vector<Player> _players;
};

#endif