#pragma once
#include "core/map/Map.hpp"
#include "Formation.hpp"
#include <SFML\Graphics.hpp>
#include <filesystem>
#include "core/map/Location.hpp"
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
        sf::VertexArray tiles_;
        sf::VertexArray tileEffects_;
        std::vector<std::unique_ptr<Formation>> formations_;
        sf::Vector2f getWindowPosition(int pos) const;
        void build_tiles();
        void build_formations();
        void build_movableLocations();

    public:
        Map(const Core::Map *map);
        const sf::Vector2f getSize() const;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
        void rebuild();
        void onEvent(sf::Event *event, sf::Vector2f cameraPosition, sf::Vector2i windowSize);
    };

}