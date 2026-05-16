#pragma once
#include "Unit.hpp"
#include "../map/Location.hpp"
#include <array>
#include <vector>
#include <optional>
#include "types.hpp"

namespace Einherjer::Core
{
    class Formation
    {
    public:
        static constexpr int CAPACITY = 7;

    private:
        std::array<std::optional<Unit>, CAPACITY> units_;
        int size_;
        owner_t owner_;
        team_t team_;
        Location location_;

    public:
        Formation();
        Formation(const Formation &f);
        Location location() const;
        vision_t vision() const;
        owner_t owner() const;
        team_t team() const;
        int getVisibilityCost(tile_t tile) const;
        bool canAdd(Formation &f) const;
        void addUnits(Formation &f);
        bool canSplit(std::vector<int> pos) const;
        bool trySplitUnit(std::vector<int> pos, Formation &f);
        void setLocation(const Location l);
        int movement() const;
        int movementCost(const tile_t tile) const;

        Formation operator+(Formation f);
        Formation &operator+=(Formation &f);

        bool atLocation(const Location l) const;
        bool isOwned(const owner_t o) const;
        bool inTeam(const team_t t) const;
    };
}