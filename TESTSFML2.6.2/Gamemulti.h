#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
#include"Mapmulti.h"

enum Directionsnake1 { W, S, A, D };
enum Directionsnake2 { Up, Down, Left, Right };
class Gamemulti {
private:
    Mapmulti mapmulti;
    //RAN1
    sf::Texture headUp1, headDown1, headLeft1, headRight1;
    sf::Texture bodyVertical1, bodyHorizontal1;
    sf::Texture tailUp1, tailDown1, tailLeft1, tailRight1;
    sf::Texture turnDownLeft1, turnDownRight1, turnUpLeft1, turnUpRight1;
    //RAN2
	sf::Texture headUp2, headDown2, headLeft2, headRight2;
	sf::Texture bodyVertical2, bodyHorizontal2;
	sf::Texture tailUp2, tailDown2, tailLeft2, tailRight2;
	sf::Texture turnDownLeft2, turnDownRight2, turnUpLeft2, turnUpRight2;
    //MOI
    sf::Texture AppleTexture, BananaTexture, WaterMelonTexture;
    void placeFood();
    std::deque<sf::Vector2i> snake1;
	std::deque<sf::Vector2i> snake2;
    sf::Vector2i food;
    Directionsnake1 dir1;
    Directionsnake2 dir2;
    bool alive1;
    bool alive2;
    float moveTimer;
    float moveInterval;
    unsigned int score1;
	unsigned int score2;
    int checkFood;
public:
    Gamemulti();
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
    void changeDirectionsnake1(Directionsnake1 d);
	void changeDirectionsnake2(Directionsnake2 d);
    void draw(sf::RenderWindow& window, sf::Font* font = nullptr);
    bool isAlive1() const { return alive1; }
    bool isAlive2() const { return alive2; }
    unsigned int getScore1() const { return score1; }
    unsigned int getScore2() const { return score2; }
};
