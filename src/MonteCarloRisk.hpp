#ifndef MONTECARLORISK_HPP
#define MONTECARLORISK_HPP
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <random>
#include <thread>
#include "Risk.hpp"

class Territory;
class Border;

/**
 * @class MonteCarloRisk
 * @brief Class to find the best moves at a given point in the game
 */
class MonteCarloRisk {
    private:
        /**
         * @brief Risk match at the current game state
         */
        Risk _risk;

    public:

        /**
         * @brief MonteCarloRisk constructor
         * @param original A copy of the game state passed to the class, to be updated after a move is chosen
         */
        MonteCarloRisk(Risk& original);

        /**
         * @brief Simulates several complete rounds of Risk starting with player 'a'
         */
        void simulate_rounds();

        /**
         * @brief Finds the best troop placement for Risk
         * @param player Player identifier
         * @param depth Simulation depth
         * @param num_threads Number of worker threads
         */
        Risk find_placement(char player, unsigned int depth, unsigned int num_threads);

        /**
         * @brief Finds the best attack for Risk
         * @param player Player identifier
         * @param depth Simulation depth
         * @param num_threads Number of worker threads
         */
        void find_attack(char player, unsigned int depth, unsigned int num_threads);

        /**
         * @brief Finds the best troop repositioning for Risk
         * @param player Player identifier
         * @param depth Simulation depth
         * @param num_threads Number of worker threads
         */
        Risk find_reposition(char player, unsigned int depth, unsigned int num_threads);

        /**
         * @brief Returns the Risk instance of MonteCarloRisk
         * @return Pointer to the Risk object of MonteCarloRisk
         */
        Risk* get_risk();

        ~MonteCarloRisk();
};

#endif
