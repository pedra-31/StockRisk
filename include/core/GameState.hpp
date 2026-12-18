#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <vector>
#include "Territory.hpp"

class GameState {
private:
    std::vector<Territory> _territories;
    int _current_player;
    int _turn;
};

#endif