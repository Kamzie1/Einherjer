#pragma once
#include "core/map/Map.hpp"
#include <SFML\Graphics.hpp>
#include <filesystem>

namespace Einherjer::Gui
{
    class Map : public sf::Drawable
    {
    private:
        inline const static std::filesystem::path tile_img = "assets/grass.png";
        inline const static float tile_height = 108;
        inline const static float tile_width = 112;
        const Core::Map *map_;
        const sf::Texture tile_;
        float scale_;
        sf::VertexArray vertices_;
        sf::Vector2f getWindowPosition(int pos) const;

    public:
        Map(const Core::Map *map);
        void build();
        const sf::Vector2f getSize() const;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    };

}