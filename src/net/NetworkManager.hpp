#pragma once
#include <SFML/Network.hpp>
#include "packets/IPacket.hpp"
#include <queue>
namespace Einherjer::Net
{
    class NetworkManager
    {
    private:
        const sf::IpAddress ip_;
        const unsigned short port_;
        int timeout_;
        sf::TcpSocket socket_;

    public:
        NetworkManager(const sf::IpAddress ip, const unsigned short port);
        NetworkManager(const sf::IpAddress ip, const unsigned short port, int timeout);
        sf::Socket::Status connect();
        void update(std::queue<std::unique_ptr<IPacket>> &actions);
        sf::Socket::Status send(sf::Packet packet);
        sf::Socket::Status mockSend(sf::Packet packet, std::queue<std::unique_ptr<IPacket>> &actions);
    };
}