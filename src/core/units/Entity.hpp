#pragma once
#include "../map/Location.hpp"
#include "types.hpp"

namespace Core
{

    /// @brief This is a concept that requires two bool functions:
    ///     isOwned() -> bool,
    ///     inTeam() -> bool,
    template <class T>
    concept Entity = requires(T e, owner_t owner, team_t team) {
        { e.isOwned(owner) } -> std::same_as<bool>;
        { e.inTeam(team) } -> std::same_as<bool>;
    };
}