#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float SPEED = 2000.0f;
const float SLOW = 0.1f;
const float R = 5.0f;
const float WALL_X = 600.0f;
const float WALL_W = 10.0f;
const float START_X = 120.0f;
const float LANE_Y = 300.0f;

bool hitWall(float x)
{
    return x + R > WALL_X && x - R < WALL_X + WALL_W;
}

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "lab3 CCD");
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    float x = START_X;
    float vx = SPEED;
    std::vector<float> trail;
    trail.push_back(x);
    std::string result = "летит";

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
                result = "летит";
            }
        }

        acc += clock.restart().asSeconds() * SLOW;
        while (acc >= DT)
        {
            acc -= DT;
            if (x > 0 && x < 1000)
            {
                x += vx * DT;
                if (hitWall(x))
                {
                    vx = -vx;
                    x = WALL_X - R;
                    result = "столкновение, отскок";
                }
                else if (vx > 0 && x - R > WALL_X + WALL_W && result == "летит")
                {
                    result = "туннелирование: пролетел сквозь стенку";
                }
                trail.push_back(x);
            }
        }

        window.clear(sf::Color(200, 20, 40));

        sf::RectangleShape wall(sf::Vector2f(WALL_W, 200));
        wall.setPosition(WALL_X, LANE_Y - 100);
        wall.setFillColor(sf::Color(100, 0, 0));
        window.draw(wall);

        for (float p : trail)
        {
            sf::CircleShape dot(2);
            dot.setPosition(p - 2, LANE_Y - 2);
            dot.setFillColor(sf::Color(1, 0, 0));
            window.draw(dot);
        }

        sf::CircleShape ball(R);
        ball.setPosition(x - R, LANE_Y - R);
        ball.setFillColor(sf::Color::Black);
        window.draw(ball);

        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(18);
        text.setPosition(20, 20);
        text.setString(ru("Дискретная проверка, dt = 1/60 с, скорость 2000 px/с\nРезультат: " + result));
        window.draw(text);

        window.display();
    }
    return 0;
}