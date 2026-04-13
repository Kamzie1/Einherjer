#pragma once
#include "types.hpp"
#include "../map/Location.hpp"

namespace Core
{
    class Building
    {
    private:
        owner_t owner_;
        team_t team_;
        Location location_;

    public:
        Building();
        Location location() const;
        owner_t owner() const;
        team_t team() const;
        bool isOwned(owner_t o) const;
        bool inTeam(team_t t) const;
    };
}