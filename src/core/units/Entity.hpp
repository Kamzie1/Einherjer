#pragma once
#include "../map/Location.hpp"
#include "types.hpp"

namespace Einherjer::Core
{

    /// @brief This is a concept that requires two bool functions:
    ///     isOwned() -> bool,
    ///     inTeam() -> bool,
    template <class T>
    concept Entity = requires(T e, const owner_t owner, const team_t team, const Location l) {
        { e.setLocation(l) } -> std::same_as<void>;
        { e.isOwned(owner) } -> std::same_as<bool>;
        { e.inTeam(team) } -> std::same_as<bool>;
    };
}