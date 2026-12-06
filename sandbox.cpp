#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float G = 800.0f;
const float E = 0.8f;
const int NORMAL_COUNT = 40;
const float LEFT = 50.0f;
const float RIGHT = 950.0f;
const float TOP = 80.0f;
const float BOTTOM = 570.0f;

struct Ball
{
    float x, y;
    float vx, vy;
    float r;
};

void moveBall(Ball& b, float dt)
{
    b.vy += G * dt;
    b.x += b.vx * dt;
    b.y += b.vy * dt;

    if (b.x - b.r < LEFT)
    {
        b.x = LEFT + b.r;
        b.vx = -b.vx * E;
    }
    if (b.x + b.r > RIGHT)
    {
        b.x = RIGHT - b.r;
        b.vx = -b.vx * E;
    }
    if (b.y + b.r > BOTTOM)
    {
        b.y = BOTTOM - b.r;
        b.vy = -b.vy * E;
    }
}

std::vector<Ball> makeBalls()
{
    std::vector<Ball> balls;
    for (int i = 0; i < NORMAL_COUNT; i++)
    {
        Ball b;
        b.r = 8.0f + 2.0f * (i % 4);
        b.x = 100.0f + (i % 10) * 80.0f;
        b.y = 120.0f + (i / 10) * 50.0f;
        b.vx = 60.0f * (i % 5) - 120.0f;
        b.vy = 0;
        balls.push_back(b);
    }
    return balls;
}

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "lab3 sandbox");
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    std::vector<Ball> balls = makeBalls();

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
                balls = makeBalls();
        }

        acc += clock.restart().asSeconds();
        if (acc > 0.25f)
            acc = 0.25f;
        while (acc >= DT)
        {
            acc -= DT;
            for (auto& b : balls)
                moveBall(b, DT);
        }

        window.clear(sf::Color(200, 20, 40));

        sf::RectangleShape box(sf::Vector2f(RIGHT - LEFT, BOTTOM - TOP));
        box.setPosition(LEFT, TOP);
        box.setFillColor(sf::Color::Transparent);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(3);
        window.draw(box);

        for (auto& b : balls)
        {
            sf::CircleShape c(b.r);
            c.setPosition(b.x - b.r, b.y - b.r);
            c.setFillColor(sf::Color::Black);
            window.draw(c);
        }

        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(18);
        text.setPosition(20, 20);
        text.setString(ru("Обычные тела: " + std::to_string(balls.size()) + ", физика 60 Гц. Пробел - заново"));
        window.draw(text);

        window.display();
    }
    return 0;
}