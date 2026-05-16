#pragma once
#include <unordered_map>
#include "Location.hpp"
#include <ranges>
#include "../units/Entity.hpp"
#include <memory>

namespace Einherjer::Core
{
    /// @brief This is a map that stores Location->Entity records and provides usefull iterators
    /// @brief This class requiers T to implement Entity concept, a concept is a group of functions a class must implement
    /// @tparam T
    template <Entity T>
    class EntityMap
    {
    protected:
        std::unordered_map<Location, std::unique_ptr<T>> mmap_;

        auto mine_(const owner_t owner) const
        {
            return [owner](const auto &pair)
            {
                return pair.second->isOwned(owner);
            };
        }

        auto team_(const team_t team) const
        {
            return [team](const auto &pair)
            {
                return pair.second->inTeam(team);
            };
        }

        auto enemy_(const team_t team) const
        {
            return [team](const auto &pair)
            {
                return !pair.second->inTeam(team);
            };
        }

        auto inLocations_(const std::span<Location> locations) const
        {
            return [locations](const auto &pair)
            {
                return pair.first.inRange(locations);
            };
        }

    public:
        /// @brief
        /// @return size of an entity map
        size_t size() const
        {
            return mmap_.size();
        }
        /// @brief Checks if EntityMap contains entity at location l
        /// @param l
        /// @return
        bool contains(const Location l) const
        {
            return mmap_.contains(l);
        }
        /// @brief Returns a reference to entity at location l
        /// @param l
        /// @return
        T *at(const Location l)
        {
            return mmap_.at(l).get();
        }
        /// @brief Returns a const reference to an entity at location l
        /// @param l
        /// @return
        const T *at(const Location l) const
        {
            return mmap_.at(l).get();
        }
        /// @brief Returns a reference to entity at location l
        /// @param l
        /// @return
        T *operator[](const Location l)
        {
            return mmap_[l].get();
        }
        /// @brief Erases entity at location l
        /// @param l
        void erase(const Location l)
        {
            mmap_.erase(l);
        }
        /// @brief tries to add entity at location l
        /// @param l
        /// @param f
        /// @return false if fails
        bool try_emplace(const Location l, std::unique_ptr<T> f)
        {
            f->setLocation(l);
            return mmap_.try_emplace(l, std::move(f)).second;
        }

        /// @brief adds a range of entities in a format of unorder_map pairs location->enitity(see usage: Map::getVisibleMap)
        /// @param iter
        void insert_range(auto iter)
        {
            mmap_.insert_range(iter);
        }

        /* ---- Iterators ---- */

        auto begin() { return mmap_.begin(); }
        auto end() { return mmap_.end(); }
        auto begin() const { return mmap_.begin(); }
        auto end() const { return mmap_.end(); }

        /// @brief Basic iterator that iterates through entire map
        /// @return
        auto iterAll()
        {
            return mmap_ | std::views::values;
        }

        auto iterAll() const
        {
            return mmap_ | std::views::values;
        }

        /// @brief Iterates over units owned by owner
        /// @param owner
        /// @return
        auto iterMine(owner_t owner)
        {
            return mmap_ | std::views::filter(mine_(owner)) | std::views::values;
        };

        auto iterMine(owner_t owner) const
        {
            return mmap_ | std::views::filter(mine_(owner)) | std::views::values;
        };

        /// @brief iterates over units owned by team
        /// @param team
        /// @return
        auto iterTeam(team_t team)
        {
            return mmap_ | std::views::filter(team_(team)) | std::views::values;
        };

        auto iterTeam(team_t team) const
        {
            return mmap_ | std::views::filter(team_(team)) | std::views::values;
        };

        /// @brief iterates over enemy units
        /// @param team
        /// @return
        auto iterEnemy(team_t team)
        {
            return mmap_ | std::views::filter(enemy_(team)) | std::views::values;
        }

        auto iterEnemy(team_t team) const
        {
            return mmap_ | std::views::filter(enemy_(team)) | std::views::values;
        }

        /// @brief iterates over units in given span of locations
        /// @param locations
        /// @return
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