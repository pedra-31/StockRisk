#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <cstddef>
#include <optional>
#include <vector>
#include "Types.hpp"
#include "Territory.hpp"

enum class CardType {
    Infantry,
    Cavalry,
    Artillery,
    Joker
};

enum class TurnPhase {
    Reinforcement,
    Attack,
    ConquestMove,
    Fortify
};

/**
 * @struct Card
 * @brief Represents a Risk territory card (empty territory_id for Joker cards)
 */
struct Card {
    CardType type;
    std::optional<TerritoryId> territory_id;
};

/**
 * @struct PendingConquest
 * @brief Tracks mandatory troop movement after conquering a territory
 */
struct PendingConquest {
    TerritoryId from_id;
    TerritoryId to_id;
    ArmyCount min_troops;
    ArmyCount max_troops;
};

/**
 * @struct Player
 * @brief Represents a player stored at index player_id in GameState::_players
 */
struct Player {
    PlayerId player_id;
    PlayerName name;
    std::vector<Card> cards;
    std::vector<TerritoryId> territories_id;
    unsigned int progressive_bonus;
    bool is_active;
};

/**
 * @class GameState
 * @brief Mutable game state designed for O(1) indexed access and fast copying across parallel simulations.
 *
 * Invariants:
 * - _territories[id].get_id() == id for all 0 <= id < _territories.size()
 * - _players[id].player_id == id for all 0 <= id < _players.size()
 * - Eliminated players are never erased from _players; their is_active flag is set to false.
 */
class GameState {
    private:
        std::vector<Territory> _territories;
        std::vector<Player> _players;

        PlayerId _current_player;
        unsigned int _turn;
        TurnPhase _phase;
        ArmyCount _unplaced_troops;
        bool _conquered_this_turn;
        std::optional<PendingConquest> _pending_conquest;

        // Card state
        std::vector<Card> _deck;
        std::vector<Card> _discard_pile;
        unsigned int _card_trade_count;

        // Inverted indexes
        std::vector<TerritoryId> _frozen_territories;
        std::vector<TerritoryId> _blocked_territories;

    public:
        GameState() = default;
        GameState(
            std::vector<Territory> territories,
            std::vector<Player> players,
            std::vector<Card> deck = {}
        );

        // O(1) indexed accessors
        const Territory& get_territory(TerritoryId territory_id) const;
        Territory& get_territory(TerritoryId territory_id);
        const std::vector<Territory>& get_territories() const;

        const Player& get_player(PlayerId player_id) const;
        Player& get_player(PlayerId player_id);
        const std::vector<Player>& get_players() const;

        std::size_t get_num_territories() const;
        std::size_t get_num_players() const;
        std::size_t get_active_player_count() const;
        bool is_valid_territory_id(TerritoryId territory_id) const;
        bool is_valid_player_id(PlayerId player_id) const;

        // Turn, phase, and card state getters
        PlayerId get_current_player() const;
        unsigned int get_turn() const;
        TurnPhase get_phase() const;
        ArmyCount get_unplaced_troops() const;
        bool has_conquered_this_turn() const;
        const std::optional<PendingConquest>& get_pending_conquest() const;

        unsigned int get_card_trade_count() const;
        const std::vector<Card>& get_deck() const;
        const std::vector<Card>& get_discard_pile() const;

        // Inverted index getters
        const std::vector<TerritoryId>& get_frozen_territories() const;
        const std::vector<TerritoryId>& get_blocked_territories() const;

        // Troops manipulation
        void set_troops(TerritoryId territory_id, ArmyCount amount);
        void add_troops(TerritoryId territory_id, ArmyCount delta);
        void remove_troops(TerritoryId territory_id, ArmyCount delta);

        // Ownership, status, and player lifecycle manipulation (keeps inverted indexes in sync)
        void set_owner(TerritoryId territory_id, PlayerId player_id);
        void set_territory_status(TerritoryId territory_id, TerritoryStatus status);
        void eliminate_player(PlayerId player_id);

        // Turn, phase, and conquest manipulation
        void set_current_player(PlayerId player_id);
        void set_phase(TurnPhase phase);
        void set_unplaced_troops(ArmyCount amount);
        void add_unplaced_troops(ArmyCount delta);
        void consume_unplaced_troops(ArmyCount delta);
        void set_conquered_this_turn(bool conquered);
        void set_pending_conquest(PendingConquest conquest);
        void clear_pending_conquest();
        void advance_turn();

        // Card manipulation
        void give_card(PlayerId player_id, Card card);
        std::optional<Card> draw_card_from_deck();
        void discard_card(Card card);
        void remove_player_card(PlayerId player_id, std::size_t card_index);
        void increment_card_trade_count();
};

#endif
