#include <SFML/Graphics.hpp>
#include <time.h>
#include <vector>
#include <iostream>
#include <sstream>


using namespace sf;

// Grid Size
const int M = 20;
const int N = 10;

int field[M][N] = { 0 };

struct Point {
    int x, y;
} a[4], b[4];

int figures[7][4] = {
    1,3,5,7, 
    2,4,5,7, 
    3,5,4,6, 
    3,5,4,7, 
    2,3,5,7, 
    3,5,7,6, 
    2,3,4,5, 
};

bool check() {
    for (int i = 0; i < 4; i++)
        if (a[i].x < 0 || a[i].x >= N || a[i].y >= M || field[a[i].y][a[i].x])
            return false;
    return true;
}

// Main Stuff 
int main() {
    srand(time(0));
    RenderWindow window(VideoMode(Vector2u(320, 480)), "Tetris");

    // Cheap Texture Logic  
    Texture t1("images/tiles.png");
    Texture t2("images/background.png");
    Texture t3("images/frame.png");

    Sprite s(t1), background(t2), frame(t3);

    Font font;
    if (!font.openFromFile("images/font.ttf")) {
        std::cerr << "Could not load font\n";
        return 1;
    }

    Text scoreText(font);  
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(sf::Vector2f(10.f, 10.f));

    int dx = 0, score = 0;
    bool rotate = 0;
    int colorNum = 1;
    float timer = 0, delay = 0.1;

    Clock clock;

    int n = rand() % 7;
    for (int i = 0; i < 4; i++) {
        a[i].x = figures[n][i] % 2;
        a[i].y = figures[n][i] / 2;
    }

    while (window.isOpen()) {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        auto handleKeyPressed = [&](Keyboard::Key key) {
            if (key == Keyboard::Key::Up)
                rotate = true;
            else if (key == Keyboard::Key::Left)
                dx = -1;
            else if (key == Keyboard::Key::Right)
                dx = 1;
            };

        while (const std::optional<Event> event = window.pollEvent()) {
            if (event->is<Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<Event::KeyPressed>())
                handleKeyPressed(keyPressed->code);
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Down))
            delay = 0.05f;

        for (int i = 0; i < 4; i++) { b[i] = a[i]; a[i].x += dx; }
        if (!check()) for (int i = 0; i < 4; i++) a[i] = b[i];

        if (rotate) {
            Point p = a[1];
            for (int i = 0; i < 4; i++) {
                int x = a[i].y - p.y;
                int y = a[i].x - p.x;
                a[i].x = p.x - x;
                a[i].y = p.y + y;
            }
            if (!check()) for (int i = 0; i < 4; i++) a[i] = b[i];
        }

        if (timer > delay) {
            for (int i = 0; i < 4; i++) { b[i] = a[i]; a[i].y += 1; }

            if (!check()) {
                for (int i = 0; i < 4; i++) field[b[i].y][b[i].x] = colorNum;

                colorNum = 1 + rand() % 7;
                n = rand() % 7;
                for (int i = 0; i < 4; i++) {
                    a[i].x = figures[n][i] % 2;
                    a[i].y = figures[n][i] / 2;
                }

                if (!check()) window.close();
            }

            timer = 0;
        }

        // Logic About Updating Player Score
        int k = M - 1;
        for (int i = M - 1; i >= 0; i--) {
            int count = 0;
            for (int j = 0; j < N; j++) {
                if (field[i][j]) count++;
                field[k][j] = field[i][j];
            }

            if (count < N) {
                k--;
            }
            else {
                score += 100;
            }
        }

        dx = 0; rotate = 0; 
        if (!Keyboard::isKeyPressed(Keyboard::Key::Down))
            delay = 0.7f;

        // Showing or Drawing things 
        window.clear(Color::White);
        window.draw(background);

        for (int row = 0; row < M; ++row){
            for (int col = 0; col < N; ++col){
                int blockType = field[row][col];
                if (blockType == 0) continue;
                sf::IntRect rect(sf::Vector2i((blockType - 1) * 18, 0), sf::Vector2i(18, 18));
                s.setTextureRect(rect);
                s.setPosition(sf::Vector2f(col * 18.f + 28.f, row * 18.f + 31.f));
                window.draw(s);
            }
        }

        for (int i = 0; i < 4; ++i){
            sf::IntRect rect(sf::Vector2i(colorNum * 18, 0), sf::Vector2i(18, 18));
            s.setTextureRect(rect);
            s.setPosition(sf::Vector2f(a[i].x * 18.f + 28.f, a[i].y * 18.f + 31.f));
            window.draw(s);
        }

        window.draw(frame);

        // To Display player Score , Not good but works pretty well 
        std::stringstream ss;
        ss << "Player Score: " << score;
        scoreText.setString(ss.str());
        window.draw(scoreText);

        window.display();
    }

    return 0;
}
