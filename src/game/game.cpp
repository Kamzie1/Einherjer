#include <SFML\Graphics.hpp>
#include <iostream>
#include <time.h>
#include "gui/Map.hpp"
#include "gui/MapCamera.hpp"
#include "core/map/Map.hpp"
namespace Einherjer
{
    void run_game()
    {
        sf::RenderWindow window(sf::VideoMode({1900, 1200}), "SFML works!");
        Core::Map map_(30, 30);
        Gui::Map map(&map_);
        Gui::MapCamera mapCamera({1900, 1200}, map.getSize(), {0, 0}, 800);
        sf::Clock clock;
        while (window.isOpen())
        {
            sf::Time dt = clock.restart();
            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                    window.close();
            }
            mapCamera.update(dt.asSeconds());

            window.clear();

            window.setView(mapCamera.getMapView());
            window.draw(map);
            window.setView(mapCamera.getMiniMapView());
            window.draw(mapCamera.getMiniMapBackgroundBox());
            window.draw(map);
            window.draw(mapCamera.getMiniMapCurrentPositionOutline());
            window.display();
        }
    }
}