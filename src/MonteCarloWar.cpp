#include "MonteCarloWar.hpp"
#include "Jogador.hpp"
#include "Continente.hpp"
#include "Divisa.hpp"
#include "Territorio.hpp"

MonteCarloRisk::MonteCarloRisk(Risk& original)
    : _risk(original) {
}

Risk MonteCarloRisk::find_placement(char player, unsigned int depth, unsigned int num_threads) {

    if (num_threads < 1 || depth < 1) {
        return Risk(0);
    }

    struct PlacementData {
        Risk risk;
        unsigned int victory_points;

        PlacementData()
            : risk(0), victory_points(0) {
        }
        PlacementData(const Risk& risk)
            : risk(risk), victory_points(1) {
        }
    };

    std::vector<PlacementData> results(num_threads);
    std::vector<std::thread> threads;

    for (unsigned int i = 0; i < num_threads; i++) {
        threads.emplace_back([&, i, depth, player]() {
            Risk risk = _risk; // explicit copy here

            // Reset the random number generator
            risk.restart_gen();

            // Simulate troop placements randomly
            risk.simulate_place_troops(player);

            // Store the risk state in data
            PlacementData data(risk);

            // Finish this player's turn
            risk.simulate_multi_attacks(player);
            risk.simulate_reposition(player);

            // Finish the turns of remaining players
            auto player_order = risk.get_player_order();
            for (auto& player_name : player_order) {
                if (player_name > player) {
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
            }

            // Run the simulation loop
            for (unsigned int d = 0; d < depth; d++) {
                for (auto& player_name : risk.get_player_order()) {
                    if (risk.get_num_players() == 1) {
                        break;
                    }
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
                // If player still exists, add victory_points
                for (auto& p : risk.get_player_order()) {
                    if (p == player) {
                        data.victory_points += risk.calculate_victory_points(player);
                        break;
                    }
                }
            }

            // std::cout << data.victory_points << "\n";
            results[i] = data;
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    PlacementData best_data;

    for (auto& data : results) {
        if (data.victory_points > best_data.victory_points) {
            best_data.victory_points = data.victory_points;
            best_data.risk = data.risk;
        }
    }

    std::cout << "Thread victory points: " << best_data.victory_points << "\n";
    best_data.risk.info_territories();

    return best_data.risk;
}

void MonteCarloRisk::find_attack(char player, unsigned int depth, unsigned int num_threads) {

    if (num_threads < 1 || depth < 1) {
        return;
    }

    struct AttackData {
        Risk risk;
        unsigned int victory_points;
        Border border;

        AttackData()
            : risk(0), victory_points(0), border(Border(0, 0)) {
        }
        AttackData(const Risk& risk, Border border)
            : risk(risk), victory_points(1), border(border) {
        }
    };

    std::vector<AttackData> results(num_threads);
    std::vector<std::thread> threads;

    for (unsigned int i = 0; i < num_threads; i++) {
        threads.emplace_back([&, i, depth, player]() {
            Risk risk = _risk; // explicit copy here

            // Reset the random number generator
            risk.restart_gen();

            // Simulate 1 random attack and return the attacked border
            Border b = risk.simulate_attack_border(player);

            // Store the risk state in data
            AttackData data(risk, b);

            // Finish this player's turn
            risk.simulate_multi_attacks(player);
            risk.simulate_reposition(player);

            // Finish the turns of remaining players
            auto player_order = risk.get_player_order();
            for (auto& player_name : player_order) {
                if (player_name > player) {
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
            }

            // Run the simulation loop
            for (unsigned int d = 0; d < depth; d++) {
                for (auto& player_name : risk.get_player_order()) {
                    if (risk.get_num_players() == 1) {
                        break;
                    }
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
                // If player still exists, add victory_points
                for (auto& p : risk.get_player_order()) {
                    if (p == player) {
                        data.victory_points += risk.calculate_victory_points(player);
                        break;
                    }
                }
            }

            // std::cout << data.victory_points << "\n";
            results[i] = data;
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    AttackData best_data;

    for (auto& data : results) {
        if (data.victory_points > best_data.victory_points) {
            best_data.victory_points = data.victory_points;
            best_data.border = data.border;
            best_data.risk = data.risk;
        }
    }

    std::cout << "Thread victory points: " << best_data.victory_points << "\n";
    std::cout << "Attacked border: ";
    best_data.border.info();
    best_data.risk.info_territories();
}

Risk MonteCarloRisk::find_reposition(char player, unsigned int depth, unsigned int num_threads) {

    if (num_threads < 1 || depth < 1) {
        return Risk(0);
    }

    struct RepositionData {
        Risk risk;
        unsigned int victory_points;

        RepositionData()
            : risk(0), victory_points(0) {
        }
        RepositionData(const Risk& risk)
            : risk(risk), victory_points(1) {
        }
    };

    std::vector<RepositionData> results(num_threads);
    std::vector<std::thread> threads;

    for (unsigned int i = 0; i < num_threads; i++) {
        threads.emplace_back([&, i, depth, player]() {
            Risk risk = _risk; // explicit copy here

            // Reset the random number generator
            risk.restart_gen();

            // Simulate troop repositioning randomly
            risk.simulate_reposition(player);

            // Store the risk state in data
            RepositionData data(risk);

            // Finish the turns of remaining players
            auto player_order = risk.get_player_order();
            for (auto& player_name : player_order) {
                if (player_name > player) {
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
            }

            // Run the simulation loop
            for (unsigned int d = 0; d < depth; d++) {
                for (auto& player_name : risk.get_player_order()) {
                    if (risk.get_num_players() == 1) {
                        break;
                    }
                    risk.simulate_place_troops(player_name);
                    risk.simulate_multi_attacks(player_name);
                    risk.simulate_reposition(player_name);
                }
                // If player still exists, add victory_points
                for (auto& p : risk.get_player_order()) {
                    if (p == player) {
                        data.victory_points += risk.calculate_victory_points(player);
                        break;
                    }
                }
            }

            // std::cout << data.victory_points << "\n";
            results[i] = data;
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    RepositionData best_data;

    for (auto& data : results) {
        if (data.victory_points > best_data.victory_points) {
            best_data.victory_points = data.victory_points;
            best_data.risk = data.risk;
        }
    }

    std::cout << "Thread victory points: " << best_data.victory_points << "\n";
    best_data.risk.info_territories();

    return best_data.risk;
}

Risk* MonteCarloRisk::get_risk() {
    return &_risk;
}

MonteCarloRisk::~MonteCarloRisk() = default;
