#include <SFML\Graphics.hpp>
#include <iostream>
#include <time.h>
//#include <SFML\Graphics>

int main()
{
    sf::RenderWindow window( sf::VideoMode( { 1920, 1080 } ), "SFML works!" );
    //sf::CircleShape shape( 100.f );
    //sf::Image Celownik;
    //Celownik.loadFromFile("D:\Projekty_graficzne_w_sfml\test_kompilatora\grafiki_do_testu\Celownik_szkwal.png");

    //sf::Texture szkwal("Yukimura_Sanada_red.png"); sf::IntRect(728, 378, 325, 325)
    sf::Texture szkwal;
    if(!szkwal.loadFromFile("assets\\Yukimura_Sanada_red.png"))
        std::cout << "Could not find the localization";
    sf::Texture bck_ground("assets\\Yukimura_Sanada_red.png");
    //szkwal.loadFromImage(Celownik);
    //Celownik.setFillColor( sf::Color::Green );
    sf::Sprite crosshair01(bck_ground);
    //crosshair01.setTexture(szkwal);
    while ( window.isOpen() )
    {
        while ( const std::optional event = window.pollEvent() )
        {
            if ( event->is<sf::Event::Closed>() )
                window.close();
        }

        window.clear();
        window.draw(crosshair01);

        bck_ground.update(szkwal);
        window.draw(crosshair01);
        window.display();
    }
}