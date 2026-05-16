#include "Map.hpp"
#include "Location.hpp"
#include <optional>
#include <queue>
#include <utility>

namespace Einherjer::Core
{
    // initialize map with empty Tiles
    Map::Map(int rows, int cols) : map_(rows * cols, 0), rows_(rows), cols_(cols) {}

    // initialize map with initializer list( e.g. {1,2,1,...})
    Map::Map(int rows, int cols, std::initializer_list<std::initializer_list<tile_t>> map) : rows_(rows), cols_(cols)
    {
        map_.reserve(rows_ * cols_);
        for (auto const &inner : map)
        {
            map_.insert(map_.end(), inner.begin(), inner.end());
        }
    }

    Map::Map(int rows, int cols, std::vector<std::vector<tile_t>> map) : rows_(rows), cols_(cols)
    {
        map_.reserve(rows_ * cols_);
        for (auto const &inner : map)
        {
            map_.insert(map_.end(), inner.begin(), inner.end());
        }
    }

    Map::Map(int rows, int cols, std::vector<tile_t> map) : rows_(rows), cols_(cols), map_(map.begin(), map.end()) {}

    const tile_t Map::getTile(const Location location) const
    {
        return map_[location.toInt(cols_)];
    }

    std::vector<Location> Map::getLocationsSeenByFormation_(const Formation &f) const
    {
        std::vector<bool> visited(rows_ * cols_, false);
        std::vector<Location> locations;
        visited.at(f.location().toInt(cols_)) = true;
        std::priority_queue<std::pair<Location, int>> pq;
        locations.push_back(f.location());
        pq.emplace(f.location(), f.vision());
        while (!pq.empty())
        {
            std::pair<Location, int> lp = pq.top();
            pq.pop();
            for (Location neighbour : lp.first.neighbours())
            {
                if (!neighbour.isValid(cols_, rows_))
                    continue;
                if (visited.at(neighbour.toInt(cols_)))
                    continue;
                int new_points = lp.second - f.getVisibilityCost(getTile(neighbour));
                if (new_points < 0)
                    continue;
                visited.at(neighbour.toInt(cols_)) = true;
                locations.push_back(neighbour);
                pq.emplace(neighbour, new_points);
            }
        }
        return locations;
    }

    void Map::appendRangeOfFormations_(auto iter)
    {
        formations_.insert_range(iter);
    }

    void Map::appendRangeOfBuildings_(auto iter)
    {
        buildings_.insert_range(iter);
    }

    std::optional<const Formation *> Map::getFormation(const Location l) const
    {
        if (formations_.contains(l))
        {
            return formations_.at(l);
        }
        return std::nullopt;
    }

    std::optional<const Building *> Map::getBuilding(const Location l) const
    {
        if (buildings_.contains(l))
        {
            return buildings_.at(l);
        }
        return std::nullopt;
    }

    void Map::moveFormation(const Location a, const Location b)
    {
        formations_.tryMove(a, b);
    }

    std::vector<std::pair<Location, int>> Map::getMovableLocations(const Location start)
    {
        std::vector<std::pair<Location, int>> locations;
        std::optional<const Formation *> f_opt = getFormation(start);
        if (!f_opt.has_value())
            return locations;
        const Formation *f = *f_opt;
        std::priority_queue<std::pair<Location, int>> pq;
        std::vector<bool> visited(rows_ * cols_, 0);
        visited.at(start.toInt(cols_)) = 1;
        locations.emplace_back(start, f->movement());
        pq.emplace(start, f->movement());
        while (!pq.empty())
        {
            auto lp = pq.top();
            pq.pop();
            for (Location neighbour : lp.first.neighbours())
            {
                if (!neighbour.isValid(rows_, cols_))
                    continue;
                int points = lp.second - f->movementCost(getTile(neighbour));
                if (points < 0)
                    continue;
                visited.at(neighbour.toInt(cols_)) = 1;
                pq.emplace(neighbour, points);
                locations.emplace_back(neighbour, points);
            }
        }
        return locations;
    }
    const FormationMap &Map::getFormations() const
    {
        return formations_;
    }
    size_t Map::getFormationsCount() const
    {
        return formations_.size();
    }
    void Map::spawn(std::unique_ptr<Formation> formation, Location l)
    {
        formations_.try_emplace(l, std::move(formation));
    }
}