#include "War.hpp"
#include "Territorio.hpp"
#include "Jogador.hpp"
#include "Divisa.hpp"
#include "Continente.hpp"

Risk::Risk(int num_players) :
    _gen(std::random_device{}()) {
    if (num_players == 0) { return; }
    read_territories("../data/territorios.txt", num_players);
    read_borders("../data/divisas.txt");
    read_continents("../data/continentes.txt");
}

void Risk::read_territories(const std::string& path, unsigned int num_players) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("File could not be opened: " + path + "\n");
    }

    std::string name;
    uint16_t id;
    char player;
    for (unsigned int i = 0; i < num_players; i++) {
        _players.emplace_back(i + 97);
    }

    while (file >> name >> id >> player) {
        for (auto& p : _players) {
            if (p.get_name() == player) {
                p.add_territory(Territory(id, name, player, 1));
                break;
            }
        }
    }
}

void Risk::read_borders(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("File could not be opened: " + path + "\n");
    }
    std::vector<Border> borders;

    uint16_t id_1;
    uint16_t id_2;

    while (file >> id_1 >> id_2) {
        borders.push_back(Border(id_1, id_2));
    }

    _borders = borders;
}

void Risk::read_continents(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("File could not be opened: " + path + "\n");
    }

    std::vector<Continent> continents;
    std::string name;
    unsigned int value;
    int size;

    while (file >> name >> value >> size) {
        if (size < 0) {
            throw std::runtime_error("Negative size in continent " + name);
        }
        std::vector<uint16_t> ids;
        for (int i = 0; i < size; ++i) {
            uint16_t id;
            if (!(file >> id)) {
                throw std::runtime_error("Error reading id for continent " + name);
            }
            ids.push_back(id);
        }
        continents.emplace_back(name, value, ids);
    }

    _continents = std::move(continents);
}

Territory* Risk::get_territory(uint16_t territory_id) {
    for (auto& p : _players) {
        try {
            return p.get_territory(territory_id);
        } catch (const std::runtime_error&) {

        } catch (...) {
            std::cout << "Unexpected error in Risk::get_territory(uint16_t territory_id)\n";
        }
    }
    throw std::runtime_error("Risk::get_territory: Territory not found for any player: " + std::to_string(territory_id));
}

std::vector<char> Risk::get_player_order() const {
    std::vector<char> list;

    for (auto& p : _players) {
        list.push_back(p.get_name());
    }

    return list;
}

Territory* Risk::get_territory(const std::string& name) {
    for (auto& p : _players) {
        try {
            return p.get_territory(name);
        } catch (const std::runtime_error&) {

        } catch (...) {
            std::cout << "Unexpected error in Risk::get_territory(const std::string& name)\n";
        }
    }
    throw std::runtime_error("Risk::get_territory: Territory not found for any player: " + name);
}

Player* Risk::get_player(char player) {
    for (auto& p : _players) {
        if (p.get_name() == player) {
            return &p;
        }
    }
    throw std::runtime_error("Risk::get_player(char player): No player exists with name: " + std::string(1, player));
}

std::vector<uint16_t> Risk::get_adjacent_territory_ids(uint16_t territory_id) {
    std::vector<uint16_t> list;

    for (auto& b : _borders) {
        if (b.has_territory(territory_id)) {
            if (b.get_v1() == territory_id) {
                list.push_back(b.get_v2());
            } else {
                list.push_back(b.get_v1());
            }
        }
    }

    if (!list.empty()) {
        return list;
    } else {
        std::cout << territory_id << std::endl;
        return list;
    }
}

std::vector<uint16_t> Risk::get_adjacent_enemy_territory_ids(char player) {
    std::vector<uint16_t> list;

    Player* p = this->get_player(player);
    auto player_territories = p->get_territory_ids();

    if (player_territories.empty()) {
        return list;
    }

    for (auto& t : player_territories) { // t represents a territory_id in player's _territories
        for (auto& t_adj : this->get_adjacent_territory_ids(t)) { // t_adj is an adjacent territory_id of t
            if (
                !(std::find(player_territories.begin(), player_territories.end(), t_adj) != player_territories.end()) && // If t_adj does not belong to player and
                !(std::find(list.begin(), list.end(), t) != list.end()) // has not already been added to list
            ) {
                list.push_back(t);
            }
        }
    }

    return list;
}

std::vector<Border> Risk::get_interesting_borders(char player) {
    // Finding the list of "interesting territories"
    Player* p = this->get_player(player);
    auto player_territories = p->get_territory_ids();
    std::vector<Territory*> interesting_territories;

    for (auto& id_t : player_territories) {
        if (p->get_territory(id_t)->get_num_troops() > 1) {
            interesting_territories.push_back(p->get_territory(id_t));
        }
    }

    std::vector<Border> interesting_borders;
    for (auto& b : _borders) {
        for (auto& t : interesting_territories) {
            if (
                !(std::find(interesting_borders.begin(), interesting_borders.end(), b) != interesting_borders.end()) &&
                (b.get_v1() == t->get_id() || b.get_v2() == t->get_id()) &&
                ((this->get_territory(b.get_v1())->get_player() == player && this->get_territory(b.get_v2())->get_player() != player) ||
                 (this->get_territory(b.get_v1())->get_player() != player && this->get_territory(b.get_v2())->get_player() == player))
            ) {
                interesting_borders.push_back(b);
            }
        }
    }

    return interesting_borders;
}

unsigned int Risk::get_num_players() {
    return _players.size();
}

void Risk::check_players() {
    for (auto it = _players.begin(); it != _players.end(); ) {
        if (it->get_territory_ids().empty()) {
            it = _players.erase(it); // erase returns the next iterator
        } else {
            ++it;
        }
    }
}

void Risk::receive_territory(Player* attacker, Territory* defender_territory) {
    // Check if attacker already owns defender_territory
    for (auto& t_id : attacker->get_territory_ids()) {
        if (t_id == defender_territory->get_id()) {
            throw std::runtime_error(
                std::string("Risk::receive_territory: Attacking player already owns territory ")
                + std::to_string(t_id)
            );
        }
    }

    // 1. Find the defender BEFORE modifying anything
    Player* defender = this->get_player(defender_territory->get_player());

    if (!defender) {
        throw std::runtime_error("Risk::receive_territory: Defending player not found");
    }

    // 2. Remove territory from defender
    Territory t = defender->remove_territory(defender_territory->get_id());

    // Set troops to 1
    t.set_troops(1);

    // 3. Update territory owner
    t.set_player(attacker->get_name());

    // 4. Add to attacker
    attacker->add_territory(t);
}

void Risk::info() {
    std::cout << "Remaining players: " << _players.size() << "\n\n";
    std::cout << "Player info:" << "\n";
    for (auto& p : _players) {
        p.info();
        std::cout << "\n\n";
    }
    std::cout << "\n\nBorder info:" << "\n";
    for (auto& b : _borders) {
        b.info();
    }
    std::cout << "\n\nContinent info:" << "\n";
    for (auto& c : _continents) {
        c.info();
    }
}

void Risk::info_territories() {
    std::cout << "Territory info:" << "\n";
    for (auto& p : _players) {
        p.info_territories();
    }
}

void Risk::restart_gen() {
    std::random_device rd;
    _gen.seed(rd());
}

void Risk::restart_gen(uint32_t seed) {
    _gen.seed(seed);
}

unsigned int Risk::calculate_victory_points(char name) {
    Player* p = this->get_player(name);

    unsigned int num_troops = p->get_territory_names().size() * 2 + p->get_num_troops();

    // Summing troops provided by continents
    for (auto& c : _continents) {
        // Note: this check could live on Player instead of Continent, keeping as-is for now
        if (c.owns_continent(p)) {
            num_troops += c.get_conquest_points();
        }
    }

    return num_troops;
}

void Risk::simulate_place_troops(char player) {
    if (get_num_players() == 1) {
        return;
    }

    Player* p = this->get_player(player);

    uint16_t num_troops = p->get_troops();
    // Summing troops provided by continents
    for (auto& c : _continents) {
        // Note: this check could live on Player instead of Continent, keeping as-is for now
        if (c.owns_continent(p)) {
            num_troops += c.get_conquest_points();
        }
    }

    p->draw_card();
    auto adj_enemy_ids = this->get_adjacent_enemy_territory_ids(player);

    if (adj_enemy_ids.empty()) {
        return;
    }

    std::uniform_int_distribution<size_t> dist(0, adj_enemy_ids.size() - 1);

    for (uint16_t i = 0; i < num_troops; i++) {
        this->get_player(player)->place_troops(adj_enemy_ids[dist(_gen)], 1);
    }
}

Border Risk::simulate_attack_border(char player) {
    // If only 1 player remains, no attack can happen
    if (get_num_players() == 1) {
        return Border(0, 0);
    }

    // Find interesting borders
    auto interesting_borders = this->get_interesting_borders(player);

    if (interesting_borders.empty()) {
        return Border(0, 0);
    }

    // Pick a random border
    std::uniform_int_distribution<uint16_t> dist2(0, (uint16_t)interesting_borders.size() - 1);
    Border attack_border = interesting_borders[dist2(_gen)];

    Territory* attack_territory = this->get_territory(attack_border.get_v1());
    Territory* defense_territory = nullptr;

    // If attack_territory belongs to player, then v2 is defense_territory
    if (attack_territory->get_player() == player) {
        defense_territory = this->get_territory(attack_border.get_v2());
    } else {
        // Otherwise swap, and v2 is attack_territory
        defense_territory = attack_territory;
        attack_territory = this->get_territory(attack_border.get_v2());
    }

    // Decide whether to attack
    std::uniform_real_distribution<double> u(0.0, 1.0);
    int advantage = attack_territory->get_num_troops() - defense_territory->get_num_troops();

    double prob = 0.4 + 0.1 * advantage;
    prob = std::clamp(prob, 0.1, 0.95);

    if (u(_gen) > prob) {
        return Border(0, 0);
    }

    std::uniform_real_distribution<double> uniform{0.0, 1.0};
    double x = uniform(_gen);

    uint16_t A;
    uint16_t D;

    if (attack_territory->get_num_troops() <= 3) {
        A = attack_territory->get_num_troops() - 1;
    } else {
        A = 3;
    }

    if (defense_territory->get_num_troops() <= 3) {
        D = defense_territory->get_num_troops();
    } else {
        D = 3;
    }

    // A3 vs D3
    if (A == 3 && D == 3) {
        if (x < 0.3497) { // A loses 3
            *attack_territory -= 3;
        } else if (x < 0.3497 + 0.2953) { // A loses 2, D loses 1
            *attack_territory -= 2;
            *defense_territory -= 1;
        } else if (x < 0.3497 + 0.2953 + 0.2248) { // A loses 1, D loses 2
            *attack_territory -= 1;
            *defense_territory -= 2;
        } else { // D loses 3
            *defense_territory -= 3;
        }
    }

    // A2 vs D3
    else if (A == 2 && D == 3) {
        if (x < 0.4483) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.4483 + 0.3241) { // A loses 1 / D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A1 vs D3
    else if (A == 1 && D == 3) {
        if (x < 0.8264) { // attacker loses 1
            *attack_territory -= 1;
        } else { // defender loses 1
            *defense_territory -= 1;
        }
    }

    // Remaining cases (classic Risk)
    // A3 vs D2
    else if (A == 3 && D == 2) {
        if (x < 0.2929) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.2929 + 0.3358) { // A loses 1, D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A2 vs D2
    else if (A == 2 && D == 2) {
        if (x < 0.2276) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.2276 + 0.3240) { // A loses 1, D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A3/A2 vs D1
    else if ((A == 3 || A == 2) && D == 1) {
        if (x < 0.3403) { // attacker loses 1
            *attack_territory -= 1;
        } else { // defender loses 1
            *defense_territory -= 1;
        }
    }

    // A1 vs D1
    else if (A == 1 && D == 1) {
        if (x < 0.4167) { // A loses 1
            *attack_territory -= 1;
        } else { // D loses 1
            *defense_territory -= 1;
        }
    }

    if (defense_territory->get_num_troops() == 0) {
        uint16_t defense_id = defense_territory->get_id();
        uint16_t attack_id = attack_territory->get_id();

        Player* attacker = this->get_player(attack_territory->get_player());

        this->receive_territory(attacker, defense_territory);

        // Re-fetch pointers after territory vector reallocation
        defense_territory = this->get_territory(defense_id);
        attack_territory = this->get_territory(attack_id);

        if (attack_territory->get_num_troops() <= 3) {
            *defense_territory += attack_territory->get_num_troops() - 2;
            *attack_territory -= attack_territory->get_num_troops() - 1;
        } else {
            *defense_territory += 2;
            *attack_territory -= 3;
        }
    }
    return attack_border;
}

void Risk::simulate_attack(char player) {
    // If only 1 player remains, no attack can happen
    if (get_num_players() == 1) {
        return;
    }

    // Find interesting borders
    auto interesting_borders = this->get_interesting_borders(player);

    if (interesting_borders.empty()) {
        return;
    }

    // Pick a random border
    std::uniform_int_distribution<uint16_t> dist2(0, (uint16_t)interesting_borders.size() - 1);
    Border attack_border = interesting_borders[dist2(_gen)];

    Territory* attack_territory = this->get_territory(attack_border.get_v1());
    Territory* defense_territory = nullptr;

    // If attack_territory belongs to player, then v2 is defense_territory
    if (attack_territory->get_player() == player) {
        defense_territory = this->get_territory(attack_border.get_v2());
    } else {
        // Otherwise swap, and v2 is attack_territory
        defense_territory = attack_territory;
        attack_territory = this->get_territory(attack_border.get_v2());
    }

    // Decide whether to attack
    std::uniform_real_distribution<double> u(0.0, 1.0);
    int advantage = attack_territory->get_num_troops() - defense_territory->get_num_troops();

    double prob = 0.4 + 0.1 * advantage;
    prob = std::clamp(prob, 0.1, 0.95);

    if (u(_gen) > prob) {
        return;
    }

    std::uniform_real_distribution<double> uniform{0.0, 1.0};
    double x = uniform(_gen);

    uint16_t A;
    uint16_t D;

    if (attack_territory->get_num_troops() <= 3) {
        A = attack_territory->get_num_troops() - 1;
    } else {
        A = 3;
    }

    if (defense_territory->get_num_troops() <= 3) {
        D = defense_territory->get_num_troops();
    } else {
        D = 3;
    }

    // A3 vs D3
    if (A == 3 && D == 3) {
        if (x < 0.3497) { // A loses 3
            *attack_territory -= 3;
        } else if (x < 0.3497 + 0.2953) { // A loses 2, D loses 1
            *attack_territory -= 2;
            *defense_territory -= 1;
        } else if (x < 0.3497 + 0.2953 + 0.2248) { // A loses 1, D loses 2
            *attack_territory -= 1;
            *defense_territory -= 2;
        } else { // D loses 3
            *defense_territory -= 3;
        }
    }

    // A2 vs D3
    else if (A == 2 && D == 3) {
        if (x < 0.4483) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.4483 + 0.3241) { // A loses 1 / D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A1 vs D3
    else if (A == 1 && D == 3) {
        if (x < 0.8264) { // attacker loses 1
            *attack_territory -= 1;
        } else { // defender loses 1
            *defense_territory -= 1;
        }
    }

    // Remaining cases (classic Risk)
    // A3 vs D2
    else if (A == 3 && D == 2) {
        if (x < 0.2929) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.2929 + 0.3358) { // A loses 1, D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A2 vs D2
    else if (A == 2 && D == 2) {
        if (x < 0.2276) { // A loses 2
            *attack_territory -= 2;
        } else if (x < 0.2276 + 0.3240) { // A loses 1, D loses 1
            *attack_territory -= 1;
            *defense_territory -= 1;
        } else { // D loses 2
            *defense_territory -= 2;
        }
    }

    // A3/A2 vs D1
    else if ((A == 3 || A == 2) && D == 1) {
        if (x < 0.3403) { // attacker loses 1
            *attack_territory -= 1;
        } else { // defender loses 1
            *defense_territory -= 1;
        }
    }

    // A1 vs D1
    else if (A == 1 && D == 1) {
        if (x < 0.4167) { // A loses 1
            *attack_territory -= 1;
        } else { // D loses 1
            *defense_territory -= 1;
        }
    }

    if (defense_territory->get_num_troops() == 0) {
        uint16_t defense_id = defense_territory->get_id();
        uint16_t attack_id = attack_territory->get_id();

        Player* attacker = this->get_player(attack_territory->get_player());

        this->receive_territory(attacker, defense_territory);

        // Re-fetch pointers after territory vector reallocation
        defense_territory = this->get_territory(defense_id);
        attack_territory = this->get_territory(attack_id);

        if (attack_territory->get_num_troops() <= 3) {
            *defense_territory += attack_territory->get_num_troops() - 2;
            *attack_territory -= attack_territory->get_num_troops() - 1;
        } else {
            *defense_territory += 2;
            *attack_territory -= 3;
        }
    }
}

void Risk::simulate_multi_attacks(char player) {
    // Generate a random number of attacks to perform
    std::uniform_int_distribution<uint16_t> dist5(0, ((uint16_t)this->get_player(player)->get_num_troops() / 2) - 1);
    for (int i = 0; i < dist5(_gen); i++) {
        this->check_players();
        this->simulate_attack(player);
    }
}

void Risk::simulate_reposition(char player) {
    if (this->get_num_players() == 1) {
        return;
    }

    Player* p = get_player(player);
    if (!p) return;

    const auto& ids = p->get_territory_ids();
    if (ids.empty()) return;

    // Collect valid territories (more than 1 troop)
    std::vector<Territory*> candidates;
    candidates.reserve(ids.size());

    for (uint16_t id : ids) {
        Territory* t = p->get_territory(id);
        if (t && t->get_num_troops() > 1) {
            candidates.push_back(t);
        }
    }

    if (candidates.empty()) return;

    // Pick a random origin territory
    std::uniform_int_distribution<size_t> dist_origin(0, candidates.size() - 1);
    Territory* origin = candidates[dist_origin(_gen)];

    int available_troops = origin->get_num_troops() - 1;
    if (available_troops <= 0) return;

    std::uniform_int_distribution<int> dist_mov(1, available_troops);
    int moves = dist_mov(_gen);

    const uint16_t origin_id = origin->get_id();

    for (int i = 0; i < moves && origin->get_num_troops() > 1; ++i) {
        auto adj_ids = get_adjacent_territory_ids(origin_id);
        if (adj_ids.empty()) break;

        std::uniform_int_distribution<size_t> dist_adj(0, adj_ids.size() - 1);
        Territory* destination = get_territory(adj_ids[dist_adj(_gen)]);

        if (!destination || destination->get_player() != player) {
            continue;
        }

        *destination += 1;
        *origin -= 1;
    }
}

Risk::~Risk() = default;
