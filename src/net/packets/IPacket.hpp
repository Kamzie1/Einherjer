#pragma once
#include "core/map/Map.hpp"
#include <SFML/Network.hpp>
namespace Einherjer::Net
{
    class IPacket
    {
    public:
        virtual ~IPacket() = default;

        virtual void execute(Core::Map *map_) const = 0;
        virtual bool deserialize(sf::Packet packet) const = 0;
        virtual sf::Packet serialize() const = 0;
    };
}