#include <SFML\Graphics.hpp>
#include <iostream>
#include <time.h>
#include "gui/Map.hpp"
#include "gui/MapCamera.hpp"
#include "core/map/Map.hpp"
#include <deque>
#include "net/packets/IPacket.hpp"
#include "net/packets/Move.hpp"
#include <memory>
namespace Einherjer
{
    void process_actions(std::deque<Net::Move> &actions, Core::Map *map_, Gui::Map *gui_map_)
    {
        for (auto &&action : actions)
        {
            action.execute(map_);
            action.executeGui(gui_map_);
        }
        actions.clear();
    }
    void run_game()
    {
        sf::RenderWindow window(sf::VideoMode({1900, 1200}), "SFML works!");
        Core::Map map_(30, 30);
        map_.spawn(std::make_unique<Core::Formation>(), {1, 1});
        Gui::Map map(&map_);
        Gui::MapCamera mapCamera({1900, 1200}, map.getSize(), {0, 0}, 800);
        sf::Clock clock;
        std::deque<Net::Move> actions;
        actions.push_back(Net::Move({1, 1}, {5, 5}));
        while (window.isOpen())
        {
            sf::Time dt = clock.restart();
            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                    window.close();
            }
            mapCamera.update(dt.asSeconds());
            process_actions(actions, &map_, &map);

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