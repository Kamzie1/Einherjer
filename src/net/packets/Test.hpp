#pragma once
#include "IPacket.hpp"
#include "core/map/Map.hpp"
#include "PacketType.hpp"
namespace Einherjer::Net
{
    class Test : public IPacket
    {
        inline const static PacketType type = PacketType::Test;

    public:
        void execute(Core::Map *map) const override;
        sf::Packet serialize() const override;
        bool deserialize(sf::Packet packet) const override;
    };
}