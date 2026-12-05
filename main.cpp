#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "lab3 test");
    sf::CircleShape ball(40);
    ball.setFillColor(sf::Color::Green);
    ball.setPosition(360, 260);

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
        }
        window.clear(sf::Color(30, 30, 40));
        window.draw(ball);
        window.display();
    }
    return 0;
}
