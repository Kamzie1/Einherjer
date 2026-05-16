#include "NetworkManager.hpp"
#include <SFML/Network.hpp>
#include "PacketFactory.hpp"
#include "packets/IPacket.hpp"
namespace Einherjer::Net
{
    NetworkManager::NetworkManager(const sf::IpAddress ip, const unsigned short port) : NetworkManager(ip, port, 5) {}

    NetworkManager::NetworkManager(const sf::IpAddress ip, const unsigned short port, int timeout) : ip_(ip), port_(port), timeout_(timeout) {}

    sf::Socket::Status NetworkManager::connect()
    {
        sf::Socket::Status status = socket_.connect(ip_, port_, sf::seconds(timeout_));
        socket_.setBlocking(false);
        return status;
    }

    void NetworkManager::update(std::queue<std::unique_ptr<IPacket>> &actions)
    {
        sf::Packet packet;
        sf::Socket::Status status = socket_.receive(packet);
        if (status == sf::Socket::Status::Done)
        {
            std::unique_ptr<IPacket> action = PacketFactory::createAction(packet);

            if (action)
            {
                actions.push(std::move(action));
            }
        }
    }
    sf::Socket::Status NetworkManager::send(sf::Packet packet)
    {
        return socket_.send(packet);
    }

    sf::Socket::Status NetworkManager::mockSend(sf::Packet packet, std::queue<std::unique_ptr<IPacket>> &actions)
    {
        std::unique_ptr<IPacket> action = PacketFactory::createAction(packet);

        if (action)
        {
            actions.push(std::move(action));
        }
        return sf::Socket::Status::Done;
    }

}