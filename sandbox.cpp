#include <SFML/Graphics.hpp>
#include <cmath>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float G = 800.0f;
const float E = 0.8f;
const int NORMAL_COUNT = 40;
const int STATIC_COUNT = 6;
const float STATIC_R = 24.0f;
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

void collide(Ball& a, Ball& b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    float minDist = a.r + b.r;
    if (dist >= minDist || dist == 0)
        return;

    float nx = dx / dist;
    float ny = dy / dist;
    float ma = a.r * a.r;
    float mb = b.r * b.r;

    float overlap = minDist - dist;
    a.x -= nx * overlap * mb / (ma + mb);
    a.y -= ny * overlap * mb / (ma + mb);
    b.x += nx * overlap * ma / (ma + mb);
    b.y += ny * overlap * ma / (ma + mb);

    float vn = (b.vx - a.vx) * nx + (b.vy - a.vy) * ny;
    if (vn > 0)
        return;

    float j = -(1 + E) * vn / (1 / ma + 1 / mb);
    a.vx -= j * nx / ma;
    a.vy -= j * ny / ma;
    b.vx += j * nx / mb;
    b.vy += j * ny / mb;
}

void collideStatic(Ball& b, const Ball& s)
{
    float dx = b.x - s.x;
    float dy = b.y - s.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    float minDist = b.r + s.r;
    if (dist >= minDist || dist == 0)
        return;

    float nx = dx / dist;
    float ny = dy / dist;
    b.x += nx * (minDist - dist);
    b.y += ny * (minDist - dist);

    float vn = b.vx * nx + b.vy * ny;
    if (vn < 0)
    {
        b.vx -= (1 + E) * vn * nx;
        b.vy -= (1 + E) * vn * ny;
    }
}

std::vector<Ball> makeStatic()
{
    std::vector<Ball> st;
    for (int i = 0; i < STATIC_COUNT; i++)
    {
        Ball s;
        s.r = STATIC_R;
        s.x = 150.0f + i * 140.0f;
        s.y = 420.0f;
        s.vx = 0;
        s.vy = 0;
        st.push_back(s);
    }
    return st;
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
    std::vector<Ball> statics = makeStatic();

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
            for (int i = 0; i < (int)balls.size(); i++)
                for (int k = i + 1; k < (int)balls.size(); k++)
                    collide(balls[i], balls[k]);
            for (auto& b : balls)
                for (auto& s : statics)
                    collideStatic(b, s);
        }

        window.clear(sf::Color(200, 20, 40));

        sf::RectangleShape box(sf::Vector2f(RIGHT - LEFT, BOTTOM - TOP));
        box.setPosition(LEFT, TOP);
        box.setFillColor(sf::Color::Transparent);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(3);
        window.draw(box);

        for (auto& s : statics)
        {
            sf::CircleShape c(s.r);
            c.setPosition(s.x - s.r, s.y - s.r);
            c.setFillColor(sf::Color(100, 0, 0));
            window.draw(c);
        }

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