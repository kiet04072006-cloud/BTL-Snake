#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Start2.h"
#include"Gamemulti.h"
using namespace sf;
using namespace std;
void Start() {
    const int WINDOW_W = 920;
    const int WINDOW_H = 720;
    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H), "SĂN RẮN - SFML");
    sf::Font font;
    if (!font.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/fontchu/font-times-new-roman.ttf")) {
        printf(" font arial.ttf\\n");
    }
    Gamemulti gamemulti;
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up) gamemulti.changeDirectionsnake2(Up);
                if (e.key.code == sf::Keyboard::Down) gamemulti.changeDirectionsnake2(Down);
                if (e.key.code == sf::Keyboard::Left) gamemulti.changeDirectionsnake2(Left);
                if (e.key.code == sf::Keyboard::Right) gamemulti.changeDirectionsnake2(Right);

				if (e.key.code == sf::Keyboard::W) gamemulti.changeDirectionsnake1(W);
				if (e.key.code == sf::Keyboard::S) gamemulti.changeDirectionsnake1(S);
				if (e.key.code == sf::Keyboard::A) gamemulti.changeDirectionsnake1(A);
				if (e.key.code == sf::Keyboard::D) gamemulti.changeDirectionsnake1(D);
                if (e.key.code == sf::Keyboard::R || e.key.code == sf::Keyboard::Space) {
                    if (!gamemulti.isAlive1()||!gamemulti.isAlive2()) gamemulti.reset();
                }
                if (e.key.code == sf::Keyboard::Escape) {
                    gamemulti.reset();
                    window.close();
                }
            }
        }
        gamemulti.update(dt);
        window.clear(sf::Color(22, 22, 22));
        gamemulti.draw(window, &font);
        window.display();
    }
}
