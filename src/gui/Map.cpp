#include "Map.hpp"

namespace Einherjer::Gui
{
    Map::Map(const Core::Map *map) : map_(map), tile_(tile_img), vertices_(sf::PrimitiveType::Triangles, map_->size() * 6), scale_(2)
    {
        build();
    }

    sf::Vector2f Map::getWindowPosition(int pos) const
    {
        float x = pos % map_->cols();
        float y = pos / map_->cols();

        if ((int)y % 2 == 0)
        {
            return sf::Vector2f(x * tile_width, y * 3 / 4 * tile_height);
        }
        else
        {
            return sf::Vector2f(x * tile_width + 0.5 * tile_width, y * 3 / 4 * tile_height);
        }
    }

    void Map::build()
    {
        int pos = 0;
        for (const int tile : *map_)
        {
            sf::Vector2f position = getWindowPosition(pos);
            //----Top Left----
            vertices_[pos * 6 + 0].position = sf::Vector2f(position);
            vertices_[pos * 6 + 0].color = sf::Color::White;
            vertices_[pos * 6 + 0].texCoords = sf::Vector2f(0, 0);

            //----Bottom Left----
            vertices_[pos * 6 + 1].position = sf::Vector2f(position.x, position.y + tile_height);
            vertices_[pos * 6 + 1].color = sf::Color::White;
            vertices_[pos * 6 + 1].texCoords = sf::Vector2f(0, tile_height);

            //----Top Right----
            vertices_[pos * 6 + 2].position = sf::Vector2f(position.x + tile_width, position.y);
            vertices_[pos * 6 + 2].color = sf::Color::White;
            vertices_[pos * 6 + 2].texCoords = sf::Vector2f(tile_width, 0);

            //----Bottom Right----
            vertices_[pos * 6 + 3].position = sf::Vector2f(position.x + tile_width, position.y + tile_height);
            vertices_[pos * 6 + 3].color = sf::Color::White;
            vertices_[pos * 6 + 3].texCoords = sf::Vector2f(tile_width, tile_height);

            //----Bottom Left----
            vertices_[pos * 6 + 4].position = sf::Vector2f(position.x, position.y + tile_height);
            vertices_[pos * 6 + 4].color = sf::Color::White;
            vertices_[pos * 6 + 4].texCoords = sf::Vector2f(0, tile_height);

            //----Top Right----
            vertices_[pos * 6 + 5].position = sf::Vector2f(position.x + tile_width, position.y);
            vertices_[pos * 6 + 5].color = sf::Color::White;
            vertices_[pos * 6 + 5].texCoords = sf::Vector2f(tile_width, 0);
            pos++;
        }
    }

    void Map::draw(sf::RenderTarget &target, sf::RenderStates states) const
    {
        states.texture = &tile_;

        target.draw(vertices_, states);
    }
    const sf::Vector2f Map::getSize() const
    {
        return {tile_width * (map_->cols()) + tile_width / 4 * 3, tile_height * map_->rows() * 7 / 8};
    }
}