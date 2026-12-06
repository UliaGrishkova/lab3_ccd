#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float G = 800.0f;
const float E = 0.8f;
const float R = 20.0f;
const int COUNT = 5;
const float FLOOR_Y = 560.0f;
const float CENTER_X = 500.0f;
const float CH_LEFT = CENTER_X - R - 1.0f;
const float CH_RIGHT = CENTER_X + R + 1.0f;
const float BOUNCE_MIN = 60.0f;
const int ITERATIONS = 10;

struct Ball
{
    float x, y;
    float vx, vy;
};

void bounds(Ball& b, bool good)
{
    if (b.x - R < CH_LEFT)
    {
        b.x = CH_LEFT + R;
        b.vx = 0;
    }
    if (b.x + R > CH_RIGHT)
    {
        b.x = CH_RIGHT - R;
        b.vx = 0;
    }
    if (b.y + R > FLOOR_Y)
    {
        b.y = FLOOR_Y - R;
        if (b.vy > 0)
        {
            float e = E;
            if (good && b.vy < BOUNCE_MIN)
                e = 0;
            b.vy = -b.vy * e;
        }
    }
}

void collide(Ball& a, Ball& b, bool good)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    if (dist >= 2 * R || dist == 0)
        return;

    float nx = dx / dist;
    float ny = dy / dist;
    float overlap = 2 * R - dist;
    a.x -= nx * overlap / 2;
    a.y -= ny * overlap / 2;
    b.x += nx * overlap / 2;
    b.y += ny * overlap / 2;

    float vn = (b.vx - a.vx) * nx + (b.vy - a.vy) * ny;
    if (vn > 0)
        return;

    float e = E;
    if (good && -vn < BOUNCE_MIN)
        e = 0;
    float j = -(1 + e) * vn / 2;
    a.vx -= j * nx;
    a.vy -= j * ny;
    b.vx += j * nx;
    b.vy += j * ny;
}

void step(std::vector<Ball>& balls, bool good)
{
    for (auto& b : balls)
    {
        b.vy += G * DT;
        b.x += b.vx * DT;
        b.y += b.vy * DT;
    }

    int iterations = good ? ITERATIONS : 1;
    for (int it = 0; it < iterations; it++)
    {
        for (auto& b : balls)
            bounds(b, good);
        for (int i = 0; i < COUNT; i++)
            for (int k = i + 1; k < COUNT; k++)
                collide(balls[i], balls[k], good);
    }
}

std::vector<Ball> makeStack()
{
    std::vector<Ball> balls;
    for (int i = 0; i < COUNT; i++)
    {
        Ball b;
        b.x = CENTER_X;
        b.y = FLOOR_Y - R - i * (2 * R + 15.0f);
        b.vx = 0;
        b.vy = 0;
        balls.push_back(b);
    }
    return balls;
}

float jitter(const std::vector<Ball>& balls)
{
    float v2 = 0;
    for (auto& b : balls)
        v2 += b.vx * b.vx + b.vy * b.vy;
    return std::sqrt(v2 / COUNT);
}

float maxOverlap(const std::vector<Ball>& balls)
{
    float m = 0;
    for (int i = 0; i < COUNT; i++)
    {
        float floorPen = balls[i].y + R - FLOOR_Y;
        if (floorPen > m)
            m = floorPen;
        for (int k = i + 1; k < COUNT; k++)
        {
            float dx = balls[k].x - balls[i].x;
            float dy = balls[k].y - balls[i].y;
            float o = 2 * R - std::sqrt(dx * dx + dy * dy);
            if (o > m)
                m = o;
        }
    }
    return m;
}

sf::String ru(const std::string& s)
{
    return sf::String::fromUtf8(s.begin(), s.end());
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(1000, 600), "lab3 stack");
    sf::Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    std::vector<Ball> balls = makeStack();
    bool good = false;
    float time = 0;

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
                if (e.key.code == sf::Keyboard::I)
                    good = !good;
                if (e.key.code == sf::Keyboard::Space || e.key.code == sf::Keyboard::I)
                {
                    balls = makeStack();
                    time = 0;
                }
            }
        }

        acc += clock.restart().asSeconds();
        if (acc > 0.25f)
            acc = 0.25f;
        while (acc >= DT)
        {
            acc -= DT;
            step(balls, good);
            time += DT;
        }

        window.clear(sf::Color(200, 20, 40));

        sf::RectangleShape floor(sf::Vector2f(1000, 600 - FLOOR_Y));
        floor.setPosition(0, FLOOR_Y);
        floor.setFillColor(sf::Color(100, 0, 0));
        window.draw(floor);

        sf::RectangleShape wallL(sf::Vector2f(6, 300));
        wallL.setPosition(CH_LEFT - 6, FLOOR_Y - 300);
        wallL.setFillColor(sf::Color(100, 0, 0));
        window.draw(wallL);

        sf::RectangleShape wallR(sf::Vector2f(6, 300));
        wallR.setPosition(CH_RIGHT, FLOOR_Y - 300);
        wallR.setFillColor(sf::Color(100, 0, 0));
        window.draw(wallR);

        for (auto& b : balls)
        {
            sf::CircleShape c(R);
            c.setPosition(b.x - R, b.y - R);
            c.setFillColor(sf::Color::Black);
            window.draw(c);
        }

        std::string name = good ? "10 итераций + без отскока при слабом ударе" : "1 итерация, отскок всегда";
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(18);
        text.setPosition(20, 20);
        text.setString(ru("Стек из 5 шаров, 60 Гц. Решатель: " + name + "\n" +
            "Время: " + std::to_string((int)time) + " с, дрожание (средняя скорость): " +
            std::to_string(jitter(balls)) + " px/с\n" +
            "Наибольшее проникновение: " + std::to_string(maxOverlap(balls)) + " px\n" +
            "I - сменить решатель, пробел - заново"));
        window.draw(text);

        window.display();
    }
    return 0;
}