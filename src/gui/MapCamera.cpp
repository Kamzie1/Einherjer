#include "MapCamera.hpp"
namespace Einherjer::Gui
{
    const sf::View &MapCamera::getMiniMapView() const
    {
        return miniMapView_;
    }
    const sf::View &MapCamera::getMapView() const
    {
        return mapView_;
    }
    const sf::RectangleShape &MapCamera::getMiniMapBackgroundBox() const
    {
        return miniMapBackgroundBox_;
    }
    const sf::RectangleShape &MapCamera::getMiniMapCurrentPositionOutline() const
    {
        return miniMapCurrentPositionOutline_;
    }
    void MapCamera::update(float dtSeconds)
    {
        sf::Vector2f movement(0.f, 0.f);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            movement.y -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            movement.y += 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            movement.x -= 1.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            movement.x += 1.f;

        if (movement.x != 0.f || movement.y != 0.f)
        {
            mapView_.move(movement * mouseSpeed_ * dtSeconds);
            miniMapCurrentPositionOutline_.move(movement * mouseSpeed_ * dtSeconds);
        }
    }
    MapCamera::MapCamera(sf::Vector2f windowSize, sf::Vector2f mapSize, sf::Vector2f position, float mouseSpeed) : mouseSpeed_(mouseSpeed)
    {
        mapView_.setSize(windowSize);
        mapView_.setCenter(position);
        miniMapView_.setSize(mapSize);
        miniMapView_.setCenter({mapSize.x / 2.f, mapSize.y / 2.f});
        miniMapView_.setViewport(sf::FloatRect({0.6f, 0.6f}, {0.4f, 0.4f}));

        initMiniMapCurrentPositionOutline_();
        initMiniMapBackgroundBox_();
    }

    void MapCamera::initMiniMapCurrentPositionOutline_()
    {
        miniMapCurrentPositionOutline_.setFillColor(sf::Color::Transparent);
        miniMapCurrentPositionOutline_.setOutlineColor(sf::Color::Red);
        miniMapCurrentPositionOutline_.setOutlineThickness(10.f);
        miniMapCurrentPositionOutline_.setSize(mapView_.getSize());
        miniMapCurrentPositionOutline_.setOrigin({mapView_.getSize().x / 2.f, mapView_.getSize().y / 2.f});
        miniMapCurrentPositionOutline_.setPosition(mapView_.getCenter());
    }
    void MapCamera::initMiniMapBackgroundBox_()
    {
        miniMapBackgroundBox_.setSize(miniMapView_.getSize());
        miniMapBackgroundBox_.setPosition({0.f, 0.f});
        miniMapBackgroundBox_.setFillColor(sf::Color(20, 20, 20, 200));
        miniMapBackgroundBox_.setOutlineColor(sf::Color(255, 215, 0));
        miniMapBackgroundBox_.setOutlineThickness(25.f);
    }

    void MapCamera::handleEvent(const sf::Event &event)
    {
    }

}