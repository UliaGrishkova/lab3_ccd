#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float SPEED = 2000.0f;
const float E = 1.0f;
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

void stepDiscrete(float& x, float& vx, std::string& result, float dt)
{
    x += vx * dt;
    if (hitWall(x))
    {
        vx = -vx * E;
        x = WALL_X - R;
        result = "столкновение, отскок";
    }
    else if (vx > 0 && x - R > WALL_X + WALL_W && result == "летит")
    {
        result = "туннелирование: пролетел сквозь стенку";
    }
}

void stepCCD(float& x, float& vx, std::string& result)
{
    float t = -1;
    if (vx > 0)
        t = (WALL_X - R - x) / vx;
    else if (vx < 0)
        t = (WALL_X + WALL_W + R - x) / vx;

    if (t >= 0 && t <= DT)
    {
        x += vx * t;
        vx = -vx * E;
        x += vx * (DT - t);
        result = "столкновение через " + std::to_string(t) + " с от начала шага, отскок";
    }
    else
    {
        x += vx * DT;
    }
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
    int mode = 0;

    sf::Clock clock;
    float acc = 0;

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed)
            {
                if (e.key.code == sf::Keyboard::C)
                    mode = (mode + 1) % 3;
                if (e.key.code == sf::Keyboard::Space || e.key.code == sf::Keyboard::C)
                {
                    x = START_X;
                    vx = SPEED;
                    trail.clear();
                    trail.push_back(x);
                    result = "летит";
                }
            }
        }

        acc += clock.restart().asSeconds() * SLOW;
        while (acc >= DT)
        {
            acc -= DT;
            if (x > 0 && x < 1000)
            {
                if (mode == 0)
                {
                    stepDiscrete(x, vx, result, DT);
                    trail.push_back(x);
                }
                else if (mode == 1)
                {
                    stepCCD(x, vx, result);
                    trail.push_back(x);
                }
                else
                {
                    for (int i = 0; i < 4; i++)
                    {
                        stepDiscrete(x, vx, result, DT / 4);
                        trail.push_back(x);
                    }
                }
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

        std::string name;
        if (mode == 0)
            name = "Дискретная проверка, 60 Гц";
        else if (mode == 1)
            name = "CCD, 60 Гц";
        else
            name = "Дискретная проверка, 240 Гц (4 шага на кадр)";
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(18);
        text.setPosition(20, 20);
        text.setString(ru(name + ", скорость 2000 px/с\nРезультат: " + result + "\nC - сменить режим, пробел - заново"));
        window.draw(text);

        window.display();
    }
    return 0;
}