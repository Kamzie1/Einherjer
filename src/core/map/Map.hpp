#pragma once

#include <vector>
#include "../units/Formation.hpp"
#include "../units/Building.hpp"
#include <span>
#include "FormationMap.hpp"
#include "BuildingMap.hpp"
#include <utility>
namespace Einherjer::Core
{
    using map_t = std::vector<tile_t>;
    class Map
    {
    private:
        int rows_;
        int cols_;
        FormationMap formations_; // maps Location to Formation
        BuildingMap buildings_;   // maps Location to building
        map_t map_;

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

        /// @brief Returns a tile at given location
        /// @param location
        /// @return
        const tile_t getTile(const Location location) const;

        /// @brief returns formation at given location
        /// @param l location we want to check
        /// @return returns an optional value, formation if there is a formation and std::nullopt if there isnt(to check run .has_value())
        std::optional<const Formation *> getFormation(const Location l) const;

        /// @brief returns building at given location
        /// @param l location we want to check
        /// @return returns an optional value, Building if there is a building at a location and std::nullopt if there isnt(to check run .has_value())
        std::optional<const Building *> getBuilding(const Location l) const;

        /// @brief Moves formation from a to b
        /// @param a
        /// @param b
        void moveFormation(const Location a, const Location b);

        /// @brief Returns a vector of location (for GUI to display)
        /// @param start
        /// @return
        std::vector<std::pair<Location, int>> getMovableLocations(const Location start);

        size_t size() const { return rows_ * cols_; }

        int rows() const { return rows_; }
        int cols() const { return cols_; }
        auto begin() const { return map_.begin(); }
        auto end() const { return map_.end(); }

        const FormationMap &getFormations() const;
        size_t getFormationsCount() const;
        void spawn(std::unique_ptr<Formation> formation, Location l);
    };
}