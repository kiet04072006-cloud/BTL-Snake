#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Start1.h"
#include"Game1.h"
#include"Game2.h"
#include"Game3.h"
using namespace sf;
using namespace std;
void Start1() {
    const int WINDOW_W = 30 * 30;
    const int WINDOW_H = 30 * 25;
    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H), "SĂN RẮN - SFML");
    sf::Font font;
    if (!font.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/fontchu/font-times-new-roman.ttf")) {
        printf(" font arial.ttf\\n");
    }
    Game1 game1;
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up) game1.changeDirection1(Up);
                if (e.key.code == sf::Keyboard::Down) game1.changeDirection1(Down);
                if (e.key.code == sf::Keyboard::Left) game1.changeDirection1(Left);
                if (e.key.code == sf::Keyboard::Right) game1.changeDirection1(Right);
                if (e.key.code == sf::Keyboard::R || e.key.code == sf::Keyboard::Space) {
                    if (!game1.isAlive()) game1.reset();
                }
                if( e.key.code == sf::Keyboard::Escape) {
                    game1.reset();
                    window.close();
				}
            }
        }
        game1.update(dt);
        window.clear(sf::Color(22, 22, 22));
        game1.draw(window, &font);
        window.display();
    }
}
void Start2() {
    const int WINDOW_W = 30 * 30;
    const int WINDOW_H = 30 * 25;
    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H), "SĂN RẮN - SFML");
    sf::Font font;
    if (!font.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/fontchu/font-times-new-roman.ttf")) {
        printf(" font arial.ttf\\n");
    }
    Game2 game2;
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up) game2.changeDirection2(UP);
                if (e.key.code == sf::Keyboard::Down) game2.changeDirection2(DOWN);
                if (e.key.code == sf::Keyboard::Left) game2.changeDirection2(LEFT);
                if (e.key.code == sf::Keyboard::Right) game2.changeDirection2(RIGHT);
                if (e.key.code == sf::Keyboard::R || e.key.code == sf::Keyboard::Space) {
                    if (!game2.isAlive()) game2.reset();
                }
                if (e.key.code == sf::Keyboard::Escape) {
                    game2.reset();
                    window.close();
                }
            }
        }
        game2.update(dt);
        window.clear(sf::Color(22, 22, 22));
        game2.draw(window, &font);
        window.display();
    }
}
void Start3() {
    const int WINDOW_W = 30 * 30;
    const int WINDOW_H = 30 * 25;
    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H), "SĂN RẮN - SFML");
    sf::Font font;
    if (!font.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/fontchu/font-times-new-roman.ttf")) {
        printf(" font arial.ttf\\n");
    }
    Game3 game3;
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up) game3.changeDirection3(Upp);
                if (e.key.code == sf::Keyboard::Down) game3.changeDirection3(Downn);
                if (e.key.code == sf::Keyboard::Left) game3.changeDirection3(Leftt);
                if (e.key.code == sf::Keyboard::Right) game3.changeDirection3(Rightt);
                if (e.key.code == sf::Keyboard::R || e.key.code == sf::Keyboard::Space) {
                    if (!game3.isAlive()) game3.reset();
                }
                if (e.key.code == sf::Keyboard::Escape) {
                    game3.reset();
                    window.close();
                }
            }
        }
        game3.update(dt);
        window.clear(sf::Color(22, 22, 22));
        game3.draw(window, &font);
        window.display();
    }
}