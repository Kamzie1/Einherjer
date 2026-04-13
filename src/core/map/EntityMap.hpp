#pragma once
#include <unordered_map>
#include "Location.hpp"
#include <ranges>
#include "../units/Entity.hpp"

namespace Core
{
    /// @brief This is a map that stores Location->Entity records and provides usefull iterators
    /// @brief This class requiers T to implement Entity concept
    /// @tparam T
    template <Entity T>
    class EntityMap
    {
    private:
        std::unordered_map<Location, T> mmap_;

        auto mine_(owner_t owner) const
        {
            return [owner](const auto &pair)
            {
                return pair.second.isOwned(owner);
            };
        }

        auto team_(team_t team) const
        {
            return [team](const auto &pair)
            {
                return pair.second.inTeam(team);
            };
        }

        auto enemy_(team_t team) const
        {
            return [team](const auto &pair)
            {
                return !pair.second.inTeam(team);
            };
        }

        auto inLocations_(std::span<Location> locations) const
        {
            return [locations](const auto &pair)
            {
                return pair.first.inRange(locations);
            };
        }

    public:
        bool contains(const Location l) const
        {
            return mmap_.contains(l);
        }
        T &at(const Location l)
        {
            return mmap_.at(l);
        }
        const T &at(const Location l) const
        {
            return mmap_.at(l);
        }
        T &operator[](const Location l)
        {
            return mmap_[l];
        }
        void erase(const Location l)
        {
            mmap_.erase(l);
        }
        void emplace(Location l, T f)
        {
            mmap_.emplace(l, f);
        }
        void insert_range(auto iter)
        {
            mmap_.insert_range(iter);
        }

        /* ---- Iterators ---- */

        auto begin()
        {
            return mmap_.begin();
        }
        auto end() { return mmap_.end(); }

        auto iterMine(owner_t owner)
        {
            return mmap_ | std::views::filter(mine_(owner)) | std::views::values;
        };

        auto iterMine(owner_t owner) const
        {
            return mmap_ | std::views::filter(mine_(owner)) | std::views::values;
        };

        auto iterTeam(team_t team)
        {
            return mmap_ | std::views::filter(team_(team)) | std::views::values;
        };

        auto iterTeam(team_t team) const
        {
            return mmap_ | std::views::filter(team_(team)) | std::views::values;
        };

        auto iterEnemy(team_t team)
        {
            return mmap_ | std::views::filter(enemy_(team)) | std::views::values;
        }

        auto iterEnemy(team_t team) const
        {
            return mmap_ | std::views::filter(enemy_(team)) | std::views::values;
        }

        auto iterInLocationsFormations(std::span<Location> locations)
        {
            return mmap_ | std::views::filter(inLocations_(locations)) | std::views::values;
        }

        auto iterInLocationsFormations(std::span<Location> locations) const
        {
            return mmap_ | std::views::filter(inLocations_(locations)) | std::views::values;
        }

        auto iterInLocations(std::span<Location> locations)
        {
            return mmap_ | std::views::filter(inLocations_(locations));
        }

        auto iterInLocations(std::span<Location> locations) const
        {
            return mmap_ | std::views::filter(inLocations_(locations));
        }
    };

}