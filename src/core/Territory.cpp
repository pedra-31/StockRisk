#include "Territory.hpp"

Territory::Territory(
            uint16_t territory_id, 
            std::string name, 
            char player, 
            unsigned int troops, 
            TerritoryStatus status, 
            bool is_capital
    ) :
      _territory_id(territory_id),
      _name(name),
      _player(player),
      _num_troops(num_troops) {
}

uint16_t Territory::get_id() const {
    return _territory_id;
}

std::string Territory::get_name() const {
    return _name;
}

char Territory::get_player() const {
    return _player;
}

unsigned int Territory::get_num_troops() const {
    return _num_troops;
}

void Territory::set_player(char new_player) {
    _player = new_player;
}

void Territory::set_troops(unsigned int number) {
    if (number < 1) {
        throw std::runtime_error("Territory::set_troops(unsigned int number): number (parameter) must be at least 1");
    }
    _num_troops = number;
}

void Territory::info() const {
    std::cout << "Id: " << _territory_id << " "
              << "Name: " << _name << " "
              << "Player: " << _player << " "
              << "Num. troops: " << _num_troops << std::endl;
}

Territory& Territory::operator+=(unsigned int x) {
    _num_troops += x;
    return *this;
}

Territory& Territory::operator-=(unsigned int x) {
    _num_troops -= x;
    return *this;
}
