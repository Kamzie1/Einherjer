#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace Einherjer::Gui
{
    class MapCamera
    {
    protected:
        sf::View mapView_;
        sf::View miniMapView_;
        sf::RectangleShape miniMapBackgroundBox_;
        sf::RectangleShape miniMapCurrentPositionOutline_;
        float mouseSpeed_;
        void initMiniMapCurrentPositionOutline_();
        void initMiniMapBackgroundBox_();

    public:
        MapCamera(sf::Vector2f windowSize, sf::Vector2f mapSize, sf::Vector2f position, float mouseSpeed);
        ~MapCamera() = default;

        const sf::View &getMapView() const;
        const sf::View &getMiniMapView() const;
        const sf::RectangleShape &getMiniMapBackgroundBox() const;
        const sf::RectangleShape &getMiniMapCurrentPositionOutline() const;
        void update(float dtSeconds);
        void handleEvent(const sf::Event &event);
    };

}