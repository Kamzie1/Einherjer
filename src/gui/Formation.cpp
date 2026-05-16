#include "Formation.hpp"

namespace Einherjer::Gui
{

    Formation::Formation(sf::Vector2f position) : texture_(img), unit_(texture_)
    {
        unit_.setPosition(position);
    }
    void Formation::draw(sf::RenderTarget &target, sf::RenderStates states) const
    {
        target.draw(unit_, states);
    }
}