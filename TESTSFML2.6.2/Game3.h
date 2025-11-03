#ifndef GAME3_H
#define GAME3_H

#include <SFML/Graphics.hpp>
#include <deque>
#include"Map3.h"

enum Direction3 { Upp, Downn, Leftt, Rightt };

class Game3 {
private:
    Map3 map3;
    sf::Texture headUp, headDown, headLeft, headRight;
    sf::Texture bodyVertical, bodyHorizontal;
    sf::Texture AppleTexture, BananaTexture, WaterMelonTexture;
    sf::Texture tailUp, tailDown, tailLeft, tailRight;
    sf::Texture turnDownLeft, turnDownRight, turnUpLeft, turnUpRight;
    void placeFood();
    std::deque<sf::Vector2i> snake;
    sf::Vector2i food;
    Direction3 dir;
    bool alive;
    float moveTimer;
    float moveInterval;
    unsigned int score;
    int checkFood;
public:
    Game3();
    void setStartspeed(float speed);
    static sf::Vector2i getDirBetween(const sf::Vector2i& a, const sf::Vector2i& b, int gridW, int gridH) {
        sf::Vector2i d;
        d.x = a.x - b.x;
        d.y = a.y - b.y;
        // xử lý wrap ngang
        if (d.x > 1) d.x = 1;
        else if (d.x < -1) d.x = 1;
        // xử lý wrap dọc
        if (d.y > 1) d.y = 1;
        else if (d.y < -1) d.y = -1;
        return d; // d ∈ {-1,0,1} cho mỗi thành phần, biểu diễn hướng từ a tới b
    }
    void reset();
    void update(float dt);
    void changeDirection3(Direction3 d);
    void draw(sf::RenderWindow& window, sf::Font* font = nullptr);
    bool isAlive() const { return alive; }
    unsigned int getScore() const { return score; }
};
#endif