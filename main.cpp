#include <SFML/Graphics.hpp>

const float R = 5.0f;
const float WALL_X = 600.0f;
const float WALL_W = 10.0f;
const float START_X = 120.0f;
const float LANE_Y = 300.0f;

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "lab3 CCD");

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color(30, 30, 40));

        sf::RectangleShape wall(sf::Vector2f(WALL_W, 200));
        wall.setPosition(WALL_X, LANE_Y - 100);
        wall.setFillColor(sf::Color(200, 200, 200));
        window.draw(wall);

        sf::CircleShape ball(R);
        ball.setPosition(START_X - R, LANE_Y - R);
        ball.setFillColor(sf::Color::Yellow);
        window.draw(ball);

        window.display();
    }
    return 0;
}