#pragma once

#include <vector>
#include "../units/Formation.hpp"
#include "../units/Building.hpp"
#include <span>
#include "EntityMap.hpp"

namespace Core
{
    struct location_and_point;
    using cost_function_t = int (*)(tile_t);              // a function type describing a function returning an int with an argument tile_t
    using available_tile_function_t = bool (*)(Location); // a function type describing a function checkoing if a tile is available. For example we return false if there is unit on the tile and we run movement
    class Map
    {
    private:
        int rows_;
        int cols_;
        EntityMap<Formation> formations_; // maps Location to Formation
        EntityMap<Building> buildings_;   // maps Location to building
        std::vector<tile_t> map_;

        /// @brief Returns a vector of positions visibale by Formation f
        /// @param f a Formation
        /// @return a vector of reachable visibale Locations
        std::vector<Location> getLocationsSeenByFormation_(const Formation &f) const;

        /// @brief Appends a range of Formations(You can get different rages see EntityMap)
        /// @param iter
        void appendRangeOfFormations_(auto iter);

        /// @brief appends a range of Buildings(You can get different rages see EntityMap)
        /// @param iter
        void appendRangeOfBuildings_(auto iter);

    public:
        Map(int rows, int cols);
        Map(int rows, int cols, std::initializer_list<std::initializer_list<tile_t>> map);
        Map(int rows, int cols, std::vector<std::vector<tile_t>> map);
        Map(int rows, int cols, std::vector<tile_t> map);

        /// @brief Returns a vector of positions reachable using dijkstra algorithm
        /// @param start starting location
        /// @param points initial points e.g. movement points
        /// @param calculate_cost a function returning an int with a tile_t argument
        /// @param can_move_function a function checking if a tile is available
        /// @return a vector of Locations and points
        std::vector<location_and_point> dijikstra(Location start, int points, cost_function_t calculate_cost, available_tile_function_t can_move_function) const;

        /// @brief Returns a tile at given location
        /// @param location
        /// @return
        tile_t getTile(const Location location) const;

        /// @brief returns formation at given location
        /// @param l location we want to check
        /// @return returns an optional value, formation if there is a formation and std::nullopt if there isnt(to check run .has_value())
        std::optional<Formation *> getFormation(const Location l);

        /// @brief returns building at given location
        /// @param l location we want to check
        /// @return returns an optional value, Building if there is a building at a location and std::nullopt if there isnt(to check run .has_value())
        std::optional<Building *> getBuilding(const Location l);

        /// @brief Returns a map without not visible elements
        /// @param team team of the player whose visibility we are calculating
        /// @return Map
        Map getVisibleMap(const team_t team) const;

        /// @brief Tries to move formation to location l
        /// @param f reference to the formation
        /// @param l location to move formation to
        /// @return returns false if it failed to move the formation
        bool tryMoveFormation(Formation &f, const Location l);
    };

    /// @brief Structure representing a location and points left on that location while traversing e.g. movement points
    struct location_and_point
    {
        Location location;
        int points;

        bool operator<(const location_and_point &other) const
        {
            if (points != other.points)
                return points < other.points;
            return location < other.location;
        }
    };
}