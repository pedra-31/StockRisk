#include <cstddef>
#include <exception>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "core/Risk.hpp"

/**
 * Main console application.
 * It allows users to interact with the game through various commands, such as:
 * - viewing game information;
 * - toggling admin mode to mutate GameState directly for debugging/testing; and
 * - simulating player actions using Monte Carlo methods.
 */
int main(void) {
    bool admin_mode = false;

    Risk main_risk;

    std::string line;
    std::string command;

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        if (!(iss >> command)) {
            continue;
        }

        if (command == "help") {
            std::cout << "\nGeneral commands:\n"
                      << "  help - Shows all available commands\n"
                      << "  admin [on|off] - Toggles or sets admin mode (currently "
                      << (admin_mode ? "ON" : "OFF") << ")\n"
                      << "  clear / cls - Clears the console screen\n"
                      << "  quit / exit - Exits the console\n"
                      << "  info - Shows game information\n"
                      << "  info_territories - Shows territory information\n"
                      << "  territory <territory_id> - Shows information about a specific territory\n\n"
                      << "Engine commands (legacy):\n"
                      << "  find_pos <player> - Finds the best placement for <player>'s current turn\n"
                      << "  find_attack <player> - Finds the best attack for <player>'s current turn\n"
                      << "  find_repos <player> - Finds the best repositioning for <player>'s current turn\n\n"
                      << "Admin commands (direct GameState mutation, requires admin mode ["
                      << (admin_mode ? "ON" : "OFF") << "]):\n"
                      << "  set_troops <territory_id> <amount>\n"
                      << "  add_troops <territory_id> <delta>\n"
                      << "  remove_troops <territory_id> <delta>\n"
                      << "  set_owner <territory_id> <player_id>\n"
                      << "  set_status <territory_id> <normal|frozen|blocked|unknown>\n"
                      << "  eliminate_player <player_id>\n"
                      << "  set_player <player_id>\n"
                      << "  set_phase <reinforcement|attack|conquest|fortify>\n"
                      << "  set_unplaced <amount>\n"
                      << "  advance_turn\n"
                      << "  give_card <player_id> <infantry|cavalry|artillery|joker> [territory_id]\n"
                      << "  draw_card <player_id>\n"
                      << "  remove_card <player_id> <card_index>\n\n";

        } else if (command == "admin") {
            std::string arg;
            if (!(iss >> arg)) {
                admin_mode = !admin_mode;
            } else if (arg == "on") {
                admin_mode = true;
            } else if (arg == "off") {
                admin_mode = false;
            } else {
                std::cout << "Usage: admin [on|off]\n";
                continue;
            }
            std::cout << "Admin mode: " << (admin_mode ? "ON" : "OFF") << "\n";

        } else if (command == "clear" || command == "cls") {
            for (int i = 0; i < 50; i++) {
                std::cout << "\n";
            }

        } else if (command == "quit" || command == "exit") {
            break;

        } else if (command == "info") {
            main_risk.info();

        } else if (command == "info_territories") {
            main_risk.info_territories();

        } else if (command == "territory") {
            TerritoryId territory_id;
            if (!(iss >> territory_id)) {
                std::cout << "Invalid input\n";
                continue;
            }
            const GameState& state = main_risk.get_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Territory not found\n";
                continue;
            }
            state.get_territory(territory_id).info();

        } else if (command == "set_troops") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            TerritoryId territory_id;
            ArmyCount amount;
            if (!(iss >> territory_id >> amount)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Invalid territory id\n";
                continue;
            }
            try {
                state.set_troops(territory_id, amount);
                std::cout << "Troops set to: " << state.get_territory(territory_id).get_num_troops() << "\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "add_troops") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            TerritoryId territory_id;
            ArmyCount delta;
            if (!(iss >> territory_id >> delta)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Invalid territory id\n";
                continue;
            }
            try {
                state.add_troops(territory_id, delta);
                std::cout << "Troops updated to: " << state.get_territory(territory_id).get_num_troops() << "\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "remove_troops") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            TerritoryId territory_id;
            ArmyCount delta;
            if (!(iss >> territory_id >> delta)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Invalid territory id\n";
                continue;
            }
            try {
                state.remove_troops(territory_id, delta);
                std::cout << "Troops updated to: " << state.get_territory(territory_id).get_num_troops() << "\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "set_owner") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            TerritoryId territory_id;
            PlayerId player_id;
            if (!(iss >> territory_id >> player_id)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Invalid territory id\n";
                continue;
            }
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            try {
                state.set_owner(territory_id, player_id);
                std::cout << "Owner updated\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "set_status") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            TerritoryId territory_id;
            std::string status_str;
            if (!(iss >> territory_id >> status_str)) {
                std::cout << "Invalid input\n";
                continue;
            }
            TerritoryStatus status;
            if (status_str == "normal") {
                status = TerritoryStatus::Normal;
            } else if (status_str == "frozen") {
                status = TerritoryStatus::Frozen;
            } else if (status_str == "blocked") {
                status = TerritoryStatus::Blocked;
            } else if (status_str == "unknown") {
                status = TerritoryStatus::Unknown;
            } else {
                std::cout << "Invalid status (use normal, frozen, blocked, or unknown)\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_territory_id(territory_id)) {
                std::cout << "Invalid territory id\n";
                continue;
            }
            try {
                state.set_territory_status(territory_id, status);
                std::cout << "Territory status updated\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "eliminate_player") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            PlayerId player_id;
            if (!(iss >> player_id)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            try {
                state.eliminate_player(player_id);
                std::cout << "Player eliminated\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "set_player") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            PlayerId player_id;
            if (!(iss >> player_id)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            try {
                state.set_current_player(player_id);
                std::cout << "Current player updated\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "set_phase") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            std::string phase_str;
            if (!(iss >> phase_str)) {
                std::cout << "Invalid input\n";
                continue;
            }
            TurnPhase phase;
            if (phase_str == "reinforcement") {
                phase = TurnPhase::Reinforcement;
            } else if (phase_str == "attack") {
                phase = TurnPhase::Attack;
            } else if (phase_str == "conquest") {
                phase = TurnPhase::ConquestMove;
            } else if (phase_str == "fortify") {
                phase = TurnPhase::Fortify;
            } else {
                std::cout << "Invalid phase (use reinforcement, attack, conquest, or fortify)\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            state.set_phase(phase);
            std::cout << "Phase updated\n";

        } else if (command == "set_unplaced") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            ArmyCount amount;
            if (!(iss >> amount)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            state.set_unplaced_troops(amount);
            std::cout << "Unplaced troops set to: " << state.get_unplaced_troops() << "\n";

        } else if (command == "advance_turn") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            state.advance_turn();
            std::cout << "Advanced to turn " << state.get_turn() << "\n";

        } else if (command == "give_card") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            PlayerId player_id;
            std::string type_str;
            if (!(iss >> player_id >> type_str)) {
                std::cout << "Invalid input\n";
                continue;
            }
            CardType card_type;
            if (type_str == "infantry") {
                card_type = CardType::Infantry;
            } else if (type_str == "cavalry") {
                card_type = CardType::Cavalry;
            } else if (type_str == "artillery") {
                card_type = CardType::Artillery;
            } else if (type_str == "joker") {
                card_type = CardType::Joker;
            } else {
                std::cout << "Invalid card type (use infantry, cavalry, artillery, or joker)\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            std::optional<TerritoryId> territory_id;
            if (card_type != CardType::Joker) {
                TerritoryId raw_territory_id;
                if (iss >> raw_territory_id) {
                    if (!state.is_valid_territory_id(raw_territory_id)) {
                        std::cout << "Invalid territory id\n";
                        continue;
                    }
                    territory_id = raw_territory_id;
                }
            }
            try {
                state.give_card(player_id, Card{card_type, territory_id});
                std::cout << "Card added\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "draw_card") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            PlayerId player_id;
            if (!(iss >> player_id)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            try {
                std::optional<Card> drawn_card = state.draw_card_from_deck();
                if (!drawn_card.has_value()) {
                    std::cout << "Deck is empty\n";
                    continue;
                }
                state.give_card(player_id, *drawn_card);
                std::cout << "Card drawn and given to player\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "remove_card") {
            if (!admin_mode) {
                std::cout << "Admin mode is disabled. Run 'admin' to enable it.\n";
                continue;
            }
            PlayerId player_id;
            std::size_t card_index;
            if (!(iss >> player_id >> card_index)) {
                std::cout << "Invalid input\n";
                continue;
            }
            GameState& state = main_risk.get_mutable_state();
            if (!state.is_valid_player_id(player_id)) {
                std::cout << "Invalid player id\n";
                continue;
            }
            try {
                state.remove_player_card(player_id, card_index);
                std::cout << "Card removed\n";
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
            }

        } else if (command == "find_pos") {
            char player_name;
            if (!(iss >> player_name)) {
                std::cout << "Invalid input\n";
            }
            try {
                main_risk.get_player(player_name);
                MonteCarloRisk mc_risk(main_risk);
                Risk temp_risk = mc_risk.find_placement(player_name, 50, 1000);
                std::cout << "Accept placement? (Y/N) ";
                std::string response;
                std::cin >> response;
                if (response == "Y" || response == "y") {
                    main_risk = temp_risk;
                }
            } catch (std::runtime_error&) {
                std::cout << "Invalid player\n";
            }

        } else if (command == "find_attack") {
            char player_name;
            if (!(iss >> player_name)) {
                std::cout << "Invalid input\n";
            }
            try {
                main_risk.get_player(player_name);
                MonteCarloRisk mc_risk(main_risk);
                mc_risk.find_attack(player_name, 30, 700);
            } catch (std::runtime_error&) {
                std::cout << "Invalid player\n";
            }

        } else if (command == "find_repos") {
            char player_name;
            if (!(iss >> player_name)) {
                std::cout << "Invalid input\n";
            }
            try {
                main_risk.get_player(player_name);
                MonteCarloRisk mc_risk(main_risk);
                Risk temp_risk = mc_risk.find_reposition(player_name, 30, 300);
                std::cout << "Accept repositioning? (Y/N) ";
                std::string response;
                std::cin >> response;
                if (response == "Y" || response == "y") {
                    main_risk = temp_risk;
                }
            } catch (std::runtime_error&) {
                std::cout << "Invalid player\n";
            }

        } else if (command == "TEST") {

        } else {
            std::cout << "Invalid command" << std::endl;
        }
    }

    return 0;
}
