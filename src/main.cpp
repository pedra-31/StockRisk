#include <iostream>
#include <sstream>
#include <string>

#include "MonteCarloRisk.hpp"
#include "Player.hpp"
#include "Risk.hpp"
#include "Continent.hpp"
#include "Border.hpp"
#include "Territory.hpp"


/**
 * Main console application. 
 * It allows users to interact with the game through various commands, such as:
 * - viewing game information; 
 * - managing territories and troops; and 
 * - simulating player actions using Monte Carlo methods. 
 * The application initializes a Risk game and provides a command-line interface for executing different operations related to the game state.
 */
int main() {

    Risk main_risk(2);

    std::string line;
    std::string command;

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        if (!(iss >> command)) {
            continue;
        }

        if (command == "help") {
            std::cout << "\nhelp - Shows all available commands\n\n"
                      << "clear/cls - Clears the console screen\n\n"
                      << "info - Shows game information\n\n"
                      << "info_territories - Shows territory information\n\n"
                      << "territory [territory] - Shows information about a specific territory\n\n"
                      << "set_troops [territory] [troops] - \nSets the number of troops in territory [territory] to [troops]\n\n"
                      << "add_troops [territory] [troops] - \nAdds [troops] troops to territory [territory]\n\n"
                      << "transfer_territory [player] [territory] - \nTransfers territory [territory] to player [player]\n\n"
                      << "draw_card [player] - \nDraws a random card for player [player]\n\n"
                      << "remove_cards [player] [cards] - \nRemoves [cards] cards from player [player]\n\n"
                      << "find_pos [player] - \nFinds the best placement for [player]'s current turn\n\n"
                      << "find_attack [player] - \nFinds the best attack for [player]'s current turn\n\n"
                      << "find_repos [player] - \nFinds the best repositioning for [player]'s current turn\n\n";

        } else if (command == "clear" || command == "cls") {
            for (int i = 0; i < 50; i++) {
                std::cout << "\n";
            }

        } else if (command == "info") {
            main_risk.info();

        } else if (command == "info_territories") {
            main_risk.info_territories();

        } else if (command == "territory") {
            std::string territory_name;
            iss >> territory_name;
            try {
                main_risk.get_territory(territory_name)->info();
            } catch (std::runtime_error&) {
                std::cout << "Territory not found\n";
            }

        } else if (command == "add_troops") {
            std::string territory_name;
            unsigned int num_troops;
            iss >> territory_name >> num_troops;
            try {
                (*main_risk.get_territory(territory_name)) += num_troops;
                std::cout << "Troops added\n";
            } catch (std::runtime_error& e) {
                std::cerr << e.what() << std::endl;
            }

        } else if (command == "set_troops") {
            std::string territory_name;
            unsigned int num_troops;
            iss >> territory_name >> num_troops;
            try {
                main_risk.get_territory(territory_name)->set_troops(num_troops);
                std::cout << "Troops set to: " << main_risk.get_territory(territory_name)->get_num_troops() << "\n";
            } catch (std::runtime_error& e) {
                std::cout << std::endl << e.what() << std::endl;
            }

        } else if (command == "transfer_territory") {
            char player_name;
            std::string territory_name;

            if (!(iss >> player_name) || !(iss >> territory_name)) {
                std::cout << "Invalid input\n";
            } else {
                try {
                    Territory* t = main_risk.get_territory(territory_name);
                    Player* p = main_risk.get_player(player_name);
                    main_risk.receive_territory(p, t);
                    std::cout << "Operation completed, territory updated\n";
                } catch (const std::runtime_error& e) {
                    std::cout << e.what() << "\n";
                }
            }

        } else if (command == "draw_card") {
            char player_name;

            if (!(iss >> player_name)) {
                std::cout << "Invalid input\n";
            } else {
                try {
                    Player* p = main_risk.get_player(player_name);
                    p->draw_card();
                    std::cout << "Card added" << std::endl;
                } catch (std::runtime_error& e) {
                    std::cout << e.what() << std::endl;
                }
            }

        } else if (command == "remove_cards") {
            char player_name;
            unsigned int num_cards;

            if (!(iss >> player_name) || !(iss >> num_cards)) {
                std::cout << "Invalid input\n";
            } else {
                try {
                    Player* p = main_risk.get_player(player_name);
                    p->remove_cards(num_cards);
                    std::cout << "Cards set to " << p->get_num_cards() << std::endl;
                } catch (std::runtime_error& e) {
                    std::cout << e.what() << std::endl;
                }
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
