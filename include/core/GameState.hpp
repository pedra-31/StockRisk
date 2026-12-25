#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <vector>
#include "Territory.hpp"

using ArmyCount = uint16_t;
using TerritoryId = uint16_t;
using PlayerId = u_int16_t;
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
    PlayerId player_id;
    PlayerName name; 
    std::vector<Card> cards;
    std::vector<TerritoryId> territories_id;
    unsigned int progressive_bonus;
    bool is_active;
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

    public:
        // Troops manipulation
        void set_troops(TerritoryId territory_id, ArmyCount amount);
        void add_troops(TerritoryId territory_id, ArmyCount delta);
        void remove_troops(TerritoryId territory_id, ArmyCount delta);

        // Ownership manipulation
        void set_owner(TerritoryId territory_id, PlayerName player);

        // Turn / phase progression
        void set_current_player(PlayerName player);
        void advance_turn();
};

#endif