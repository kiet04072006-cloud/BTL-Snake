#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Mapmulti.h"
using namespace sf;
using namespace std;

const int	CELL_SIZE = 20;
const int   MAP_W = 46;
const int   MAP_H = 36;

void Mapmulti::setWall() {
    for (int i = 0; i < MAP_H; i++) {
        for (int j = 0; j < MAP_W; j++) {
            if (i == 0 || j == 0 || i == MAP_H - 1 || j == MAP_W - 1)
                Onwallmulti[i][j] = 1;
        }
    }
}




bool Mapmulti::isWall(int x, int y) const {
    if (x >= 0 && x < MAP_W && y >= 0 && y < MAP_H)
        return Onwallmulti[y][x];
    return false;
}


void Mapmulti::drawWall(RenderWindow& window) {
    sf::RectangleShape cell(sf::Vector2f((float)CELL_SIZE - 1.f, (float)CELL_SIZE - 1.f));
    //Texture bgTexture;
    //if (!bgTexture.loadFromFile("C:/C++/Test SFML true/background.jfif")) {
    //    cout << "Không tìm thấy ảnh nền!\n";
    //}

    //Sprite background(bgTexture);
    //background.setScale(
    //    (float)(MAP_W * CELL_SIZE) / bgTexture.getSize().x,
    //    (float)(MAP_H * CELL_SIZE) / bgTexture.getSize().y
    //);
    for (int i = 0; i < MAP_H; i++) {
        for (int j = 0; j < MAP_W; j++) {
            cell.setPosition((float)j * CELL_SIZE, (float)i * CELL_SIZE);
            if ((i + j) % 2 == 0)
                cell.setFillColor(Color(164, 229, 109));
            else
                cell.setFillColor(Color(154, 215, 97));

            window.draw(cell);
        }
    }

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (Onwallmulti[y][x]) {
                cell.setPosition((float)x * CELL_SIZE, (float)y * CELL_SIZE);
                cell.setFillColor(Color::Red);
                window.draw(cell);
            }
        }
    }
}


