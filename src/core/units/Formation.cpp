#include "Formation.hpp"
#include "../map/Location.hpp"

namespace Einherjer::Core
{
    Formation::Formation() : size_(0), owner_(0), team_(0), location_()
    {
        units_.fill(std::nullopt);
    }

    Formation::Formation(const Formation &f)
    {
        for (int i = 0; i < CAPACITY; i++)
        {
            units_[i] = f.units_[i];
        }
        size_ = f.size_;
        location_ = f.location_;
        owner_ = f.owner_;
        team_ = f.team_;
    }

    Location Formation::location() const
    {
        return location_;
    }

    vision_t Formation::vision() const
    {
        return 10;
    }

    owner_t Formation::owner() const
    {
        return owner_;
    }
    team_t Formation::team() const
    {
        return team_;
    }
    int Formation::getVisibilityCost(tile_t tile) const
    {
        return 2;
    }
    bool Formation::canAdd(Formation &f) const
    {
        return f.size_ + size_ <= CAPACITY;
    }

    void Formation::addUnits(Formation &f)
    {
        if (!canAdd(f))
            return;
        Formation dummy;
        int id = 0;
        for (auto unit : units_)
        {
            if (!unit.has_value())
                continue;
            dummy.units_[id++] = *unit;
        }

        for (auto unit : f.units_)
        {
            if (!unit.has_value())
                continue;
            dummy.units_[id++] = *unit;
        }

        std::swap(units_, dummy.units_);
        size_ = size_ + f.size_;
    }

    bool Formation::canSplit(std::vector<int> pos) const
    {
        if (pos.size() < 1 || pos.size() > 7)
            return false;
        for (int p : pos)
        {
            if (p < 0 || p >= CAPACITY)
                return false;
            if (!units_.at(p).has_value())
                return false;
        }
        return true;
    }

    bool Formation::trySplitUnit(std::vector<int> pos, Formation &f)
    {
        if (!canSplit(pos))
            return false;

        Formation split;
        int id = 0;
        for (int p : pos)
        {
            split.units_[id++] = units_[p];
            units_[p] = std::nullopt;
        }
        std::swap(split.units_, f.units_);
        size_ -= static_cast<int>(pos.size());
        f.size_ = pos.size();
        return true;
    }
    void Formation::setLocation(const Location l)
    {
        location_ = l;
    }
    Formation &Formation::operator+=(Formation &f)
    {
        this->addUnits(f);
        return *this;
    }
    Formation Formation::operator+(Formation f)
    {
        Formation result = *this;
        result += f;
        return result;
    }

    bool Formation::atLocation(Location l) const
    {
        return location_ == l;
    }
    bool Formation::isOwned(owner_t o) const
    {
        return owner_ == o;
    }

    bool Formation::inTeam(team_t t) const
    {
        return team_ == t;
    }

    int Formation::movementCost(const tile_t tile) const
    {
        return 5;
    }

    int Formation::movement() const
    {
        return 5;
    }
}