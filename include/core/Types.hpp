#ifndef TYPES_HPP
#define TYPES_HPP

#include <cstdint>
#include <limits>

using ArmyCount = std::uint16_t;
using TerritoryId = std::uint16_t;
using PlayerId = std::uint16_t;
using PlayerName = char;

constexpr TerritoryId INVALID_TERRITORY_ID = std::numeric_limits<TerritoryId>::max();
constexpr PlayerId INVALID_PLAYER_ID = std::numeric_limits<PlayerId>::max();

#endif
