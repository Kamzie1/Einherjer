#pragma once
#include <cstdint>
#include <SFML/Network.hpp>
namespace Einherjer::Net
{
#define LIST_OF_PACKET_TYPES \
    PACKET(Move)

    enum class PacketType : std::int32_t
    {
#define PACKET(packet_type) packet_type,
        LIST_OF_PACKET_TYPES
#undef PACKET
    };

    inline sf::Packet &operator<<(sf::Packet &packet, PacketType type)
    {
        return packet << static_cast<std::int32_t>(type);
    }

    inline sf::Packet &operator>>(sf::Packet &packet, PacketType &type)
    {
        std::int32_t typeInt;
        packet >> typeInt;
        type = static_cast<PacketType>(typeInt);
        return packet;
    }

}