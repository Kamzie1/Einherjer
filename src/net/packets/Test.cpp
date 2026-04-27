#include "Test.hpp"
#include <iostream>
#include <cstdint>
namespace Einherjer::Net
{
    void Test::execute(Core::Map *map) const
    {
        std::cout << "print moving";
    }

    sf::Packet Test::serialize() const
    {
        sf::Packet packet;
        packet << type;
        return packet;
    }

    bool Test::deserialize(sf::Packet packet) const
    {
        PacketType id;
        packet >> id;
        if (id != type)
        {
            return false;
        }
        return true;
    }
}