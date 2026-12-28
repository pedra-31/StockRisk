#ifndef RISK_HPP
#define RISK_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <random>
#include <string>

#include "Types.hpp"
#include "GameState.hpp"

class Map;
class GameRules;

enum class ActionError {
    None,
    GameOver,
    InvalidPhase,
    InvalidTerritory,
    InvalidPlayer,
    NotTerritoryOwner,
    FriendlyTarget,
    NotAdjacent,
    TerritoryUnavailable,
    InsufficientTroops,
    InvalidAmount,
    InvalidCardSet,
    PendingConquestRequired,
    NoPendingConquest
};

/**
 * @struct ActionResult
 * @brief Outcome of a deterministic game action or replay consolidation step
 */
struct ActionResult {
    bool valid = false;
    ActionError error = ActionError::None;
};

/**
 * @struct AttackResult
 * @brief Outcome of a combat action
 */
struct AttackResult {
    bool valid = false;
    ActionError error = ActionError::None;
    ArmyCount attacker_losses = 0;
    ArmyCount defender_losses = 0;
    bool conquered = false;
};

/**
 * @class Risk
 * @brief Main class of the game. Combines Map, GameRules, and GameState to validate and execute actions.
 */
class Risk {
    private:
        /**
         * @brief Random number generator
         */
        std::mt19937 _gen;

        GameState _state;                           // owned, copied per thread/simulation
        std::shared_ptr<const Map> _map;            // shared, read-only, non-owning
        std::shared_ptr<const GameRules> _rules;    // shared, read-only, non-owning

    public:
        /**
         * @brief Default constructor.
         */
        Risk();

        /**
         * @brief Risk constructor. Initializes the game with a fixed map, fixed rules, and the initial state.
         */
        Risk(std::shared_ptr<const Map> map, std::shared_ptr<const GameRules> rules, GameState state);

        // O(1) lookups by index (name lookup delegates to Map)
        const Territory* get_territory(const std::string& name) const;
        const Territory* get_territory(TerritoryId territory_id) const;
        const Player* get_player(PlayerId player_id) const;

        const GameState& get_state() const;
        GameState& get_mutable_state();
        const Map& get_map() const;
        const GameRules& get_rules() const;

        // Game actions (validate against Map, GameRules, and GameState, then execute)
        ActionResult place_troops(TerritoryId territory_id, ArmyCount amount);
        ActionResult trade_cards(const std::array<std::size_t, 3>& card_indices);
        AttackResult balanced_blitz_attack(TerritoryId from_id, TerritoryId to_id);
        ActionResult resolve_conquest_move(ArmyCount amount);
        ActionResult fortify(TerritoryId from_id, TerritoryId to_id, ArmyCount amount);
        ActionResult end_turn();

        // Replay consolidation for non-deterministic actions
        // (place_troops, trade_cards, resolve_conquest_move, and fortify are already deterministic)
        ActionResult apply_attack_result(
            TerritoryId from_id,
            TerritoryId to_id,
            ArmyCount attacker_losses,
            ArmyCount defender_losses,
            ArmyCount troops_moved
        );
        ActionResult apply_end_turn(std::optional<Card> drawn_card);

        /**
         * @brief Resets the random number generator with a specific seed
         * @param seed Seed for the random number generator
         */
        void reseed(std::uint32_t seed);

        /**
         * @brief Returns true if game is over (completed objective or 1 active player left), else false
         */
        bool is_game_over() const;

        /**
         * @brief Prints game info to stdout, calling info on component classes
         */
        void info() const;

        /**
         * @brief Prints territory info to stdout
         */
        void info_territories() const;

        ~Risk();
};

#endif

