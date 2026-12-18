#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <vector>
#include "Territory.hpp"

struct Player{
    char _name; 
    std::vector<char> _cards;
    std::vector<uint16_t> _territories;
    unsigned int _card_round;
}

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