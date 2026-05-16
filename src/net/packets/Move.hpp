#pragma once
#include "IPacket.hpp"
#include "PacketType.hpp"
#include "core/map/Location.hpp"
namespace Einherjer::Net
{

    class Move : public IPacket
    {
    private:
        inline constexpr static PacketType TYPE = PacketType::Move;
        Core::Location a_;
        Core::Location b_;

    public:
        Move() = default;
        Move(Core::Location a, Core::Location b);
        void execute(Core::Map *map_) const override;
        void executeGui(Gui::Map *map_) const override;
        bool deserialize(sf::Packet packet) override;
        sf::Packet serialize() const override;
    };
}