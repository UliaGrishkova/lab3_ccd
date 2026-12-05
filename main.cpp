#include <SFML/Graphics.hpp>
#include <vector>

const float DT = 1.0f / 60.0f;
const float SPEED = 2000.0f;
const float SLOW = 0.1f;
const float R = 5.0f;
const float WALL_X = 600.0f;
const float WALL_W = 10.0f;
const float START_X = 120.0f;
const float LANE_Y = 300.0f;

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "lab3 CCD");

    float x = START_X;
    float vx = SPEED;
    std::vector<float> trail;
    trail.push_back(x);

    sf::Clock clock;
    float acc = 0;

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Space)
            {
                x = START_X;
                vx = SPEED;
                trail.clear();
                trail.push_back(x);
            }
        }

        acc += clock.restart().asSeconds() * SLOW;
        while (acc >= DT)
        {
            acc -= DT;
            if (x < 1000)
            {
                x += vx * DT;
                trail.push_back(x);
            }
        }

        window.clear(sf::Color(30, 30, 40));

        sf::RectangleShape wall(sf::Vector2f(WALL_W, 200));
        wall.setPosition(WALL_X, LANE_Y - 100);
        wall.setFillColor(sf::Color(200, 200, 200));
        window.draw(wall);

        for (float p : trail)
        {
            sf::CircleShape dot(2);
            dot.setPosition(p - 2, LANE_Y - 2);
            dot.setFillColor(sf::Color(120, 120, 255));
            window.draw(dot);
        }

        sf::CircleShape ball(R);
        ball.setPosition(x - R, LANE_Y - R);
        ball.setFillColor(sf::Color::Yellow);
        window.draw(ball);

        window.display();
    }
    return 0;
}