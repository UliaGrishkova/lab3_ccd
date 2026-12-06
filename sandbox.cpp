#include <SFML/Graphics.hpp>
#include <chrono>
#include <cmath>
#include <string>
#include <vector>

const float DT = 1.0f / 60.0f;
const float G = 800.0f;
const float E = 0.8f;
const int NORMAL_COUNT = 40;
const int STATIC_COUNT = 6;
const float STATIC_R = 24.0f;
const int FAST_COUNT = 5;
const float FAST_SPEED = 2000.0f;
const float FAST_R = 5.0f;
const float WALL_X = 880.0f;
const float WALL_W = 10.0f;
const float LEFT = 50.0f;
const float RIGHT = 950.0f;
const float TOP = 95.0f;
const float BOTTOM = 570.0f;

struct Ball
{
    float x, y;
    float vx, vy;
    float r;
};

void moveBall(Ball& b, float dt)
{
    b.x += b.vx * dt;
    b.y += b.vy * dt;

    if (b.x - b.r < LEFT)
    {
        b.x = LEFT + b.r;
        b.vx = -b.vx * E;
    }
    if (b.x + b.r > WALL_X)
    {
        b.x = WALL_X - b.r;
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

struct Stats
{
    int launches = 0;
    int hits = 0;
    int tunnels = 0;
    int fastSlow = 0;
};

const float LANES[FAST_COUNT] = { 130.0f, 190.0f, 250.0f, 520.0f, 550.0f };

void launchFast(Ball& f, int i, Stats& st)
{
    f.r = FAST_R;
    f.x = 70.0f + (st.launches * 7) % 33;
    f.y = LANES[i];
    f.vx = FAST_SPEED;
    f.vy = 0;
    st.launches++;
}

bool lostFast(const Ball& f)
{
    float speed = std::sqrt(f.vx * f.vx + f.vy * f.vy);
    return f.x - f.r < LEFT || f.y < TOP || f.y > BOTTOM || speed < 300.0f;
}

void moveFast(Ball& f, int i, float dt, Stats& st)
{
    float oldX = f.x;
    f.x += f.vx * dt;
    f.y += f.vy * dt;

    if (f.x + f.r > WALL_X && f.x - f.r < WALL_X + WALL_W)
    {
        f.x = WALL_X - f.r;
        f.vx = -f.vx;
        st.hits++;
    }
    else if (oldX < WALL_X && f.x > WALL_X + WALL_W)
    {
        st.tunnels++;
        launchFast(f, i, st);
    }
    else if (lostFast(f))
    {
        launchFast(f, i, st);
    }
}

void moveFastCCD(Ball& f, int i, float dt, Stats& st)
{
    float t = -1;
    if (f.vx > 0)
        t = (WALL_X - f.r - f.x) / f.vx;

    if (t >= 0 && t <= dt)
    {
        f.x += f.vx * t;
        f.vx = -f.vx;
        f.x += f.vx * (dt - t);
        st.hits++;
    }
    else
    {
        f.x += f.vx * dt;
        if (lostFast(f))
            launchFast(f, i, st);
    }
    f.y += f.vy * dt;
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

struct World
{
    std::vector<Ball> balls;
    std::vector<Ball> statics;
    std::vector<Ball> fast;
    Stats st;
};

World makeWorld()
{
    World w;
    w.balls = makeBalls();
    w.statics = makeStatic();
    w.fast.resize(FAST_COUNT);
    for (int i = 0; i < FAST_COUNT; i++)
        launchFast(w.fast[i], i, w.st);
    return w;
}

void collideFastSlow(Ball& f, Ball& b, float t, Stats& st)
{
    Ball p = b;
    p.x = b.x + b.vx * t;
    p.y = b.y + b.vy * t;

    float oldVx = f.vx;
    float oldVy = f.vy;
    collide(f, p);
    if (f.vx != oldVx || f.vy != oldVy)
        st.fastSlow++;

    b.vx = p.vx;
    b.vy = p.vy;
    b.x = p.x - p.vx * t;
    b.y = p.y - p.vy * t;
}

int stepWorld(World& w, int mode)
{
    for (auto& b : w.balls)
        b.vy += G * DT;

    int sub = (mode == 1) ? 4 : 1;
    float dtFast = DT / sub;
    for (int k = 1; k <= sub; k++)
    {
        float t = k * dtFast;
        for (int i = 0; i < FAST_COUNT; i++)
        {
            if (mode == 2)
                moveFastCCD(w.fast[i], i, dtFast, w.st);
            else
                moveFast(w.fast[i], i, dtFast, w.st);

            for (auto& b : w.balls)
                collideFastSlow(w.fast[i], b, t, w.st);
        }
    }

    for (auto& b : w.balls)
        moveBall(b, DT);
    for (int i = 0; i < (int)w.balls.size(); i++)
        for (int k = i + 1; k < (int)w.balls.size(); k++)
            collide(w.balls[i], w.balls[k]);
    for (auto& b : w.balls)
        for (auto& s : w.statics)
            collideStatic(b, s);

    return sub;
}

double checksum(const World& w)
{
    double sum = 0;
    for (auto& b : w.balls)
        sum += b.x * 1.0 + b.y * 2.0;
    for (auto& f : w.fast)
        sum += f.x * 3.0;
    return sum;
}

std::string runTest(int mode)
{
    const int STEPS = 600;
    World a = makeWorld();
    auto t0 = std::chrono::high_resolution_clock::now();
    for (int s = 0; s < STEPS; s++)
        stepWorld(a, mode);
    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count() / STEPS;

    World b = makeWorld();
    for (int s = 0; s < STEPS; s++)
        stepWorld(b, mode);

    std::string same = (checksum(a) == checksum(b)) ? "совпадает" : "НЕ совпадает";
    return std::to_string(ms) + " мс на шаг, туннелирований " + std::to_string(a.st.tunnels) +
        ", попаданий в стенку " + std::to_string(a.st.hits) +
        ", ударов быстрый-обычный " + std::to_string(a.st.fastSlow) + ", повтор " + same;
}

std::string modeName(int mode)
{
    if (mode == 0)
        return "60 Гц";
    if (mode == 1)
        return "240 Гц";
    return "CCD 60 Гц";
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

    World w = makeWorld();
    int mode = 1;
    std::string testText;

    sf::Clock clock;
    float acc = 0;
    double physMs = 0;
    int fastSteps = 0;

    while (window.isOpen())
    {
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed)
            {
                if (e.key.code == sf::Keyboard::F)
                    mode = (mode + 1) % 3;
                if (e.key.code == sf::Keyboard::Space || e.key.code == sf::Keyboard::F)
                    w = makeWorld();
                if (e.key.code == sf::Keyboard::T)
                {
                    testText = "Тест 600 шагов (10 с):\n";
                    for (int m = 0; m < 3; m++)
                        testText += modeName(m) + ": " + runTest(m) + "\n";
                }
            }
        }

        acc += clock.restart().asSeconds();
        if (acc > 0.25f)
            acc = 0.25f;

        auto t0 = std::chrono::high_resolution_clock::now();
        fastSteps = 0;
        while (acc >= DT)
        {
            acc -= DT;
            fastSteps += stepWorld(w, mode);
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        physMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

        double v2 = 0;
        for (auto& b : w.balls)
            v2 += b.vx * b.vx + b.vy * b.vy;
        double rms = std::sqrt(v2 / w.balls.size());

        window.clear(sf::Color(200, 20, 40));

        sf::RectangleShape box(sf::Vector2f(RIGHT - LEFT, BOTTOM - TOP));
        box.setPosition(LEFT, TOP);
        box.setFillColor(sf::Color::Transparent);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(3);
        window.draw(box);

        sf::RectangleShape wall(sf::Vector2f(WALL_W, BOTTOM - TOP));
        wall.setPosition(WALL_X, TOP);
        wall.setFillColor(sf::Color(100, 0, 0));
        window.draw(wall);

        for (auto& s : w.statics)
        {
            sf::CircleShape c(s.r);
            c.setPosition(s.x - s.r, s.y - s.r);
            c.setFillColor(sf::Color(100, 0, 0));
            window.draw(c);
        }

        for (auto& b : w.balls)
        {
            sf::CircleShape c(b.r);
            c.setPosition(b.x - b.r, b.y - b.r);
            c.setFillColor(sf::Color::Black);
            window.draw(c);
        }

        for (auto& f : w.fast)
        {
            sf::CircleShape c(f.r);
            c.setPosition(f.x - f.r, f.y - f.r);
            c.setFillColor(sf::Color::Yellow);
            window.draw(c);
        }

        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(16);
        text.setPosition(20, 8);
        text.setString(ru("Неподвижные: " + std::to_string(w.statics.size() + 1) +
            ", обычные: " + std::to_string(w.balls.size()) + " (60 Гц)" +
            ", быстрые: " + std::to_string(FAST_COUNT) + " (" + modeName(mode) + ")\n" +
            "Запусков: " + std::to_string(w.st.launches) +
            ", попаданий: " + std::to_string(w.st.hits) +
            ", туннелирований: " + std::to_string(w.st.tunnels) +
            ", ударов быстрый-обычный: " + std::to_string(w.st.fastSlow) + "\n" +
            "Физика: " + std::to_string(physMs) + " мс/кадр, шагов быстрых за кадр: " + std::to_string(fastSteps) +
            ", средняя скорость шаров " + std::to_string((int)rms) + " px/с\n" +
            "F - режим быстрых, T - тест, пробел - заново"));
        window.draw(text);

        sf::Text test;
        test.setFont(font);
        test.setCharacterSize(16);
        test.setPosition(70, 110);
        test.setString(ru(testText));
        window.draw(test);

        window.display();
    }
    return 0;
}