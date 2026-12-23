#include "Territory.hpp"

std::ostream& operator<<(std::ostream& os, TerritoryStatus status) {
    switch (status) {
        case TerritoryStatus::Normal:  return os << "Normal";
        case TerritoryStatus::Frozen:  return os << "Frozen";
        case TerritoryStatus::Blocked: return os << "Blocked";
        case TerritoryStatus::Unknown: return os << "Unknown";
        default:                       return os << "Invalid";
    }
}

Territory::Territory(
            TerritoryId territory_id, 
            std::string name, 
            PlayerName player, 
            ArmyCount num_troops, 
            TerritoryStatus status, 
            bool is_capital
        ) :
      _territory_id(territory_id),
      _name(name),
      _player(player),
      _num_troops(num_troops),
      _status(status),
      _is_capital(is_capital) {
}

TerritoryId Territory::get_id() const {
    return _territory_id;
}

std::string Territory::get_name() const {
    return _name;
}

PlayerName Territory::get_player() const {
    return _player;
}

ArmyCount Territory::get_num_troops() const {
    return _num_troops;
}

TerritoryStatus Territory::get_status() const{
    return _status;
}

bool Territory::get_is_capital() const{
    return _is_capital;
}

void Territory::set_player(PlayerName new_player) {
    _player = new_player;
}

void Territory::set_status(TerritoryStatus new_status){
    _status = new_status;
}
void Territory::set_capital(bool new_value){
    _is_capital = new_value;
}

void Territory::set_troops(ArmyCount number) {
    if (number < 1) {
        throw std::runtime_error("Territory::set_troops(unsigned int number): number (parameter) must be at least 1");
    }
    _num_troops = number;
}

void Territory::info() const {
    std::cout << "Id: " << _territory_id << " "
              << "Name: " << _name << " "
              << "Player: " << _player << " "
              << "Num. troops: " << _num_troops << " "
              << "Status: " << _status << " "
              << "Is capital (?): " << _is_capital << std::endl;
}

Territory& Territory::operator+=(ArmyCount x) {
    _num_troops += x;
    return *this;
}

Territory& Territory::operator-=(ArmyCount x) {
    _num_troops -= x;
    return *this;
}
