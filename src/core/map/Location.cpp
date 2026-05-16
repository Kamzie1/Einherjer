#include "Location.hpp"
#include "map_exceptions.hpp"
#include <array>
#include <cstdlib>

namespace Einherjer::Core
{
    bool cubicLocation::valid(int q, int r, int s)
    {
        return q + r + s == 0;
    }

    cubicLocation::cubicLocation() : q(0), r(0), s(0) {}
    cubicLocation::cubicLocation(const axialLocation &a) : q(a.q), r(a.r), s(-a.q - a.r) {}
    cubicLocation::cubicLocation(int q, int r, int s)
    {
        if (!valid(q, r, s))
        {
            throw incorrectLocation("incorrect cubic location q+r+s!=0");
        }
        this->q = q;
        this->r = r;
        this->s = s;
    }
    cubicLocation::cubicLocation(const Location &location)
    {
        q = location.x;
        r = location.y - int((location.x - std::abs(location.x) % 2) / 2);
        s = -q - r;
    }

    axialLocation::axialLocation() : q(0), r(0) {}
    axialLocation::axialLocation(int q, int r) : q(q), r(r) {}
    axialLocation::axialLocation(const cubicLocation &c) : q(c.q), r(c.r) {}

    Location::Location() : x(0), y(0) {}
    Location::Location(int x, int y) : x(x), y(y) {}
    Location::Location(const cubicLocation &c)
    {
        x = c.q;
        y = c.r + int((x - std::abs(x) % 2) / 2);
    }

    std::array<Location::Direction, 7> Location::all_directions()
    {
        return std::array<Location::Direction, 7>{
            Location::Direction::north,
            Location::Direction::north_east,
            Location::Direction::south_east,
            Location::Direction::south,
            Location::Direction::south_west,
            Location::Direction::north_west,
            Location::Direction::indeterminate};
    }
    cubicLocation Location::toCubic() const
    {
        cubicLocation c(*this);
        return c;
    }
    int Location::toInt(int cols_) const
    {
        return y * cols_ + x;
    }

    Location Location::cubicToLocation(const cubicLocation &location)
    {
        Location l(location);
        return l;
    }

    bool Location::isValid(int X, int Y) const
    {
        if (x < 0 || y < 0)
            return false;
        if (x >= X || y >= Y)
            return false;
        return true;
    }

    Neighbours Location::neighbours() const
    {
        return get_neighbours({x, y});
    }

    bool Location::inRange(std::span<Location> locations) const
    {
        for (Location l : locations)
        {
            if (l == *this)
            {
                return true;
            }
        }
        return false;
    }

    Neighbours get_neighbours(Location location)
    {
        Neighbours n;
        set_neighbours(location, n);
        return n;
    }

    void set_neighbours(Location location, Neighbours &res)
    {
        res[0].x = location.x;
        res[0].y = location.y - 1;

        res[1].x = location.x + 1;
        res[1].y = location.y - (((location.x & 1) == 0) ? 1 : 0);

        res[2].x = location.x + 1;
        res[2].y = location.y + (((location.x & 1) == 1) ? 1 : 0);

        res[3].x = location.x;
        res[3].y = location.y + 1;

        res[4].x = location.x - 1;
        res[4].y = location.y + (((location.x & 1) == 1) ? 1 : 0);

        res[5].x = location.x - 1;
        res[5].y = location.y - (((location.x & 1) == 0) ? 1 : 0);
    }

    bool are_neighbours(Location a, Location b)
    {
        switch (a.y - b.y)
        {
        case 1:
            switch (a.x - b.x)
            {
            case 1:
            case -1:
                return (a.x & 1) == 0;
            case 0:
                return true;
            default:
                return false;
            }
        case -1:
            switch (a.x - b.x)
            {
            case 1:
            case -1:
                return (b.x & 1) == 0;
            case 0:
                return true;
            default:
                return false;
            }
        case 0:
            return ((a.x - b.x) == 1) || ((a.x - b.x) == -1);
        default:
            return false;
        }
    }

    int distance(Location a, Location b)
    {
        cubicLocation ca = a.toCubic();
        cubicLocation cb = b.toCubic();
        return (std::abs(ca.q - cb.q) + std::abs(ca.r - cb.r) + std::abs(ca.s - cb.s)) / 2;
    }

}
