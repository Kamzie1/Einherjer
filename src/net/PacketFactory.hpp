#pragma once
#include "packets/IPacket.hpp"
#include <SFML/Network.hpp>
#include <cstdint>
#include "packets/PacketType.hpp"
#include "packets/Move.hpp"
namespace Einherjer::Net
{
    class PacketFactory
    {
    public:
        static std::unique_ptr<IPacket> createAction(sf::Packet &packet)
        {
            std::int32_t typeInt;

            if (!(packet >> typeInt))
            {
                return nullptr;
            }

            PacketType type = static_cast<PacketType>(typeInt);

            switch (type)
            {
#define PACKET(packet_type)                            \
    case PacketType::packet_type:                      \
    {                                                  \
        auto action = std::make_unique<packet_type>(); \
        if (action->deserialize(packet))               \
        {                                              \
            return action;                             \
        }                                              \
        else                                           \
        {                                              \
            return nullptr;                            \
        }                                              \
    }
                LIST_OF_PACKET_TYPES
#undef PACKET
            default:
                return nullptr;
            }
        }
    };
}