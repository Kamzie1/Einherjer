#pragma once
#include "core/units/Formation.hpp"
#include <SFML\Graphics.hpp>

namespace Einherjer::Gui
{
    class Formation : public sf::Drawable
    {
        inline const static std::filesystem::path img = "assets/Yukimura_Sanada_red.png";
        inline const static float height = 55;
        inline const static float width = 67;
        const sf::Texture texture_;
        sf::Sprite unit_;

    public:
        Formation(sf::Vector2f position);
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    };
}