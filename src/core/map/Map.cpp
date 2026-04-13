#include "Map.hpp"
#include "Location.hpp"
#include <optional>
#include <queue>

namespace Core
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

    tile_t Map::getTile(const Location location) const
    {
        return map_[location.toInt(cols_)];
    }

    std::vector<Location> Map::getLocationsSeenByFormation_(const Formation &f) const
    {
        std::vector<bool> visited(rows_ * cols_, false);
        std::vector<Location> locations;
        visited.at(f.location().toInt(cols_)) = true;
        std::priority_queue<location_and_point> pq;
        locations.push_back(f.location());
        pq.emplace(f.location(), f.vision());
        while (!pq.empty())
        {
            location_and_point lp = pq.top();
            pq.pop();
            for (Location neighbour : lp.location.neighbours())
            {
                if (!neighbour.isValid(cols_, rows_))
                    continue;
                if (visited.at(neighbour.toInt(cols_)))
                    continue;
                int new_points = lp.points - f.getVisibilityCost(getTile(neighbour));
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

    std::vector<location_and_point> Map::dijikstra(Location start, int points, cost_function_t cost_function, available_tile_function_t can_move_function) const
    {
        std::vector<bool> visited(rows_ * cols_, false);
        std::vector<location_and_point> locations;
        visited.at(start.toInt(cols_)) = true;
        std::priority_queue<location_and_point> pq;
        locations.emplace_back(start, points);
        pq.emplace(start, points);
        while (!pq.empty())
        {
            location_and_point lp = pq.top();
            pq.pop();
            for (Location neighbour : lp.location.neighbours())
            {
                if (!neighbour.isValid(cols_, rows_))
                    continue;
                if (visited.at(neighbour.toInt(cols_)))
                    continue;
                if (!can_move_function(neighbour))
                    continue;
                int new_points = lp.points - cost_function(getTile(neighbour));
                if (new_points < 0)
                    continue;
                visited.at(neighbour.toInt(cols_)) = true;
                locations.emplace_back(neighbour, new_points);
                pq.emplace(neighbour, new_points);
            }
        }
        return locations;
    }

    Map Map::getVisibleMap(const team_t team) const
    {
        std::vector<tile_t> visibleTiles(rows_ * cols_, 0);
        std::vector<Location> visibleLocations;
        for (const Formation &f : formations_.iterTeam(team))
        {
            visibleLocations.insert_range(visibleLocations.end(), getLocationsSeenByFormation_(f));
            for (Location location : visibleLocations)
            {
                visibleTiles[location.toInt(cols_)] = map_[location.toInt(cols_)];
            }
        }
        Map visibleMap(rows_, cols_, visibleTiles);
        visibleMap.appendRangeOfFormations_(formations_.iterInLocations(visibleLocations));
        visibleMap.appendRangeOfBuildings_(buildings_.iterInLocations(visibleLocations));
        return visibleMap;
    }

    std::optional<Formation *> Map::getFormation(const Location l)
    {
        if (formations_.contains(l))
        {
            return &formations_.at(l);
        }
        return std::nullopt;
    }

    std::optional<Building *> Map::getBuilding(const Location l)
    {
        if (buildings_.contains(l))
        {
            return &buildings_.at(l);
        }
        return std::nullopt;
    }

    bool Map::tryMoveFormation(Formation &f, const Location l)
    {
        if (!l.isValid(cols_, rows_))
            return false;
        std::optional<Formation *> formation = getFormation(l);
        if (formation.has_value())
        {
            Formation form = **formation;
            if (form.canAdd(f))
            {
                form += f;
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            f.move(l);
            return true;
        }
    }
}
