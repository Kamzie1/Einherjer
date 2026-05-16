#include "Move.hpp"

namespace Einherjer::Net
{
    inline sf::Packet &operator<<(sf::Packet &packet, Core::Location location)
    {
        return packet << static_cast<std::int32_t>(location.x) << static_cast<std::int32_t>(location.y);
    }

    inline sf::Packet &operator>>(sf::Packet &packet, Core::Location location)
    {
        std::int32_t x, y;
        packet >> x >> y;
        location.x = x;
        location.y = y;
        return packet;
    }

    Move::Move(Core::Location a, Core::Location b) : a_(a), b_(b) {}
    void Move::execute(Core::Map *map_) const
    {
        map_->moveFormation(a_, b_);
    }
    void Move::executeGui(Gui::Map *map_) const
    {
        map_->rebuild();
    }
    bool Move::deserialize(sf::Packet packet)
    {
        PacketType type;
        packet >> type;
        if (type != TYPE)
        {
            return false;
        }
        packet >> a_;
        packet >> b_;
        return true;
    }
    sf::Packet Move::serialize() const
    {
        sf::Packet packet;
        packet << TYPE;
        packet << a_ << b_;
        return packet;
    }

} // namespace Einherjer::Net
