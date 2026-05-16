#pragma once
#include <array>
#include <vector>
#include <functional>
#include <span>
#include <tuple>
#include <cstddef>

namespace Einherjer::Core
{
    struct Location;
    struct axialLocation;
    struct Neighbours;

    /// @brief qubic notation for hex-grid see: https://www.redblobgames.com/grids/hexagons/
    struct cubicLocation
    {
        int q, r, s;

        cubicLocation();
        cubicLocation(int q, int r, int s);
        cubicLocation(const Location &location);
        cubicLocation(const axialLocation &a);
        static bool valid(int q, int r, int s);
    };

    struct axialLocation
    {
        int q, r;

        axialLocation();
        axialLocation(int q, int r);
        axialLocation(const cubicLocation &c);
    };

    /// @brief  normal x,y notation
    struct Location
    {
        int x, y;
        Location();
        Location(int x, int y);
        Location(const cubicLocation &location);

        enum class Direction
        {
            north,
            north_east,
            south_east,
            south,
            south_west,
            north_west,
            indeterminate
        };

        /// @brief Returns all possible directions
        /// @return
        static std::array<Direction, 7> all_directions();

        /// @brief Rotates a direction clock-wise
        /// @param d Initial direction
        /// @param steps number of steps
        /// @return new Direction
        static constexpr Direction rotate_direction(Direction d, int steps = 1) // constexpr means it is known at compilation
        {
            if (d == Direction::indeterminate)
            {
                return Direction::indeterminate;
            }

            // static cast casts to a type safely
            int adjusted_steps = ((steps % 6) + 6) % 6;
            return Direction{(static_cast<int>(d) + (adjusted_steps % 6)) % 6};
        }

        /// @brief returns opposite direction
        /// @param d
        /// @return
        static constexpr Direction get_opposite_direction(Direction d)
        {
            return rotate_direction(d, 3);
        }

        bool operator<(const Location &l) const { return std::tie(x, y) < std::tie(l.x, l.y); } // tie compares x to x and then y to y
        bool operator==(const Location &l) const { return x == l.x && y == l.y; }
        bool operator!=(const Location &l) const { return !operator==(l); }

        /// @brief converts cubic notation to standard
        /// @param location in cubic notation
        /// @return Location
        static Location cubicToLocation(const cubicLocation &location);

        /// @brief returns cubic representation of location
        /// @return
        cubicLocation toCubic() const;

        /// @brief returns a location as an index in a one-dimensional array
        /// @return
        int toInt(int cols_) const;

        /// @brief Checks if the location is valid
        /// @param X Maximum X coordinate e.g. cols_
        /// @param Y Maximum Y coordinate e.g. rows_
        /// @return True if location is valid, False otherwise
        bool isValid(int X, int Y) const;

        /// @brief Return his neigbours
        /// @return
        Neighbours neighbours() const;

        /// @brief Checks if a location is inside a range of locations
        /// @param
        /// @return
        bool inRange(std::span<Location> locations) const;
    };

    /// @brief type representing neighbours of a tile
    struct Neighbours
    {
        std::array<Location, 6> values;

        Location &operator[](std::size_t i) { return values[i]; }
        const Location &operator[](std::size_t i) const { return values[i]; }

        auto begin() { return values.begin(); }
        auto end() { return values.end(); }
        auto begin() const { return values.begin(); }
        auto end() const { return values.end(); }
    };

    /// @brief Fills neighbours table with neighbours of location
    /// @param location location whose neighbours we are getting
    /// @param neighbours neighbours of location
    void set_neighbours(Location location, Neighbours &neighbours);

    /// @brief  Returns neighbours of location
    /// @param location
    /// @param neighbours
    Neighbours get_neighbours(Location location);

    /// @brief Checks if two locations are adjecent
    /// @param a Location
    /// @param b Location
    /// @return True if two locations are adjecent
    bool are_neighbours(Location a, Location b);

    /// @brief Calculates manhattan distance for two locations
    /// @param a
    /// @param b
    /// @return
    int distance(Location a, Location b);

}

namespace std
{
    template <>
    struct hash<Einherjer::Core::Location>
    {
        std::size_t operator()(const Einherjer::Core::Location &loc) const
        {
            // TODO: Refactor
            std::size_t h1 = std::hash<int>{}(loc.x);
            std::size_t h2 = std::hash<int>{}(loc.y);
            return h1 ^ (h2 << 1);
        }
    };
}