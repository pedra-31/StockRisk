#include "Jogador.hpp"
#include "Territorio.hpp"
#include "Divisa.hpp"

Player::Player(char name) :
    _name(name),
    _card_round(0),
    _gen(std::random_device{}()) {
}

char Player::get_name() const {
    return _name;
}

unsigned int Player::get_num_cards() const {
    return _cards.size();
}

const std::vector<uint16_t> Player::get_territory_ids() const {
    std::vector<uint16_t> list;
    for (auto& t : _territories) {
        list.push_back(t.get_id());
    }
    return list;
}

const std::vector<std::string> Player::get_territory_names() const {
    std::vector<std::string> list;
    for (auto& t : _territories) {
        list.push_back(t.get_name());
    }
    return list;
}

unsigned int Player::get_num_troops() const {
    unsigned int num_troops = 0;
    for (auto& t : _territories) {
        num_troops += t.get_num_troops();
    }
    return num_troops;
}

Territory* Player::get_territory(uint16_t territory_id) {
    for (auto& t : _territories) {
        if (t.get_id() == territory_id) {
            return &t;
        }
    }
    throw std::runtime_error("Player::get_territory(uint16_t territory_id): Territory not found for player " + _name);
}

Territory* Player::get_territory(const std::string& territory_name) {
    for (auto& t : _territories) {
        if (t.get_name() == territory_name) {
            return &t;
        }
    }
    throw std::runtime_error("Player::get_territory(const std::string& territory_name): Territory not found for player " + _name);
}

void Player::add_territory(Territory territory) {
    for (auto& t : _territories) {
        if (t.get_id() == territory.get_id()) {
            throw std::runtime_error("Player::add_territory(Territory territory): Territory already exists for player " + _name);
        }
    }
    _territories.push_back(territory);
}

Territory Player::remove_territory(uint16_t territory_id) {
    for (auto it = _territories.begin(); it != _territories.end(); ++it) {
        if (it->get_id() == territory_id) {
            Territory removed = *it;  // make a copy
            _territories.erase(it);   // remove from vector
            return removed;           // return the copy
        }
    }

    throw std::runtime_error("Player::remove_territory(uint16_t territory_id): Territory does not belong to player " + _name);
}

void Player::draw_card() {
    std::uniform_int_distribution<int> dist(97, 99);
    _cards.push_back(dist(_gen));
}

void Player::remove_cards(unsigned int n) {
    n = std::min(n, (unsigned int)_cards.size());
    _cards.erase(_cards.begin(), _cards.begin() + n);
}

void Player::remove_cards(char type, int qty) {
    for (auto it = _cards.begin(); it != _cards.end() && qty > 0; ) {
        if (*it == type) {
            it = _cards.erase(it);
            qty--;
        } else {
            ++it;
        }
    }
}

unsigned int Player::trade_cards() {
    int count_a = 0, count_b = 0, count_c = 0;

    for (char c : _cards) {
        if (c == 'a') count_a++;
        else if (c == 'b') count_b++;
        else if (c == 'c') count_c++;
        else throw std::runtime_error("Player::trade_cards(): invalid card");
    }

    bool traded = false;

    // Priority: 3 of a kind
    if (count_a >= 3) {
        remove_cards('a', 3);
        traded = true;
    }
    else if (count_b >= 3) {
        remove_cards('b', 3);
        traded = true;
    }
    else if (count_c >= 3) {
        remove_cards('c', 3);
        traded = true;
    }
    // Next: 1 of each
    else if (count_a >= 1 && count_b >= 1 && count_c >= 1) {
        remove_cards('a', 1);
        remove_cards('b', 1);
        remove_cards('c', 1);
        traded = true;
    }

    if (!traded) return 0;

    unsigned int troops;
    switch (_card_round) {
        case 0: troops = 4; break;
        case 1: troops = 6; break;
        case 2: troops = 8; break;
        case 3: troops = 10; break;
        case 4: troops = 12; break;
        default: troops = (_card_round - 2) * 5;
    }

    _card_round++;
    return troops;
}

void Player::info() {
    std::cout << "Player: " << _name << "\nNumber of cards: " << _cards.size()
              << "\nNumber of territories: " << _territories.size() << "\nTerritories:\n";
    info_territories();
}

void Player::info_territories() {
    for (auto& t : _territories) {
        t.info();
    }
}

unsigned int Player::get_troops() {
    return (unsigned int)(_territories.size() / 2) + trade_cards();
}

void Player::place_troops(uint16_t territory_id, unsigned int quantity) {
    for (auto& t : _territories) {
        if (t.get_id() == territory_id) {
            t += quantity;
            return;
        }
    }
    // throw std::runtime_error("Player::place_troops(uint16_t territory_id, unsigned int quantity) Territory not found");
}

void Player::place_troops(const std::string& territory_name, unsigned int quantity) {
    for (auto& t : _territories) {
        if (t.get_name() == territory_name) {
            t += quantity;
            return;
        }
    }
    throw std::runtime_error("Player::place_troops(const std::string& territory_name, unsigned int quantity) Territory not found");
}
