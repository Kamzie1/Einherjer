#include "Building.hpp"

namespace Einherjer::Core
{
    Building::Building() : owner_(0), team_(0), location_() {}

    Location Building::location() const
    {
        return location_;
    }

    owner_t Building::owner() const
    {
        return owner_;
    }

    team_t Building::team() const
    {
        return team_;
    }

    bool Building::isOwned(const owner_t o) const
    {
        return owner_ == o;
    }

    bool Building::inTeam(const team_t t) const
    {
        return team_ == t;
    }

    void Building::setLocation(const Location l)
    {
        location_ = l;
    }
}
