#ifndef GAMERULES_HPP
#define GAMERULES_HPP

enum class CardMode {
    Fixed,
    Progressive
};

enum class GameMode {
    Classic,
    Capital,
    SecretMission
};

enum class FogOfWarMode {
    Disabled,
    Standard
};

class GameRules {
private:
    
    GameMode _game_mode;
    CardMode _card_mode;
    FogOfWarMode _fog_of_war;

    bool _frozen_territories;
    bool _blocked_territories;
    bool _territory_card_bonus;

    unsigned int _initial_armies;
    unsigned int _max_players;
};

#endif