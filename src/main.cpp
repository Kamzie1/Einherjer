#include <SFML\Graphics.hpp>
#include <iostream>
#include <time.h>
#include "gui/Map.hpp"
#include "core/map/Map.hpp"
// #include <SFML\Graphics>

int main()
{
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "SFML works!");
    Core::Map map_(10, 10);
    Gui::Map map(&map_);
    sf::View camera(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));
    camera.zoom(2.0f);
    window.setView(camera);
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();

        window.draw(map);
        window.display();
    }
}