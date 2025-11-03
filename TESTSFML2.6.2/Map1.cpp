#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Map1.h"
using namespace sf;
using namespace std;

const int	CELL_SIZE = 30;
const int   MAP_W = 30;
const int   MAP_H = 25;

void Map1::setWall() {
    for (int i = 0; i < MAP_H; i++)
        for (int j = 0; j < MAP_W; j++)
            Onwall1[i][j] = 0;

    // Cột dọc bên trái
    for (int i = 0; i < 25; i++) Onwall1[i][10] = 1;

    // Cột dọc giữa
    for (int i = 0; i < 12; i++) Onwall1[i][18] = 1;

    // Thanh ngang nối giữa hai cột dọc
    for (int j = 0; j < 10; j++) Onwall1[16][j] = 1;

    // Cột dọc ngắn ở giữa bên phải
    for (int i = 15; i < 25; i++) Onwall1[i][18] = 1;

    // Cột dọc bên phải
    for (int i = 8; i < 19; i++) Onwall1[i][29] = 1;

    // Thanh ngang trên phải
    for (int j = 19; j < 30; j++) Onwall1[11][j] = 1;

    for (int j = 26; j < 30; j++) Onwall1[0][j] = 1;
    for (int i = 0; i < 4; i++) Onwall1[i][29] = 1;
}




bool Map1::isWall(int x, int y) const {
    if (x >= 0 && x < MAP_W && y >= 0 && y < MAP_H)
        return Onwall1[y][x];
    return false;
}


void Map1::drawWall(RenderWindow& window) {
    sf::RectangleShape cell(sf::Vector2f((float)CELL_SIZE - 1.f, (float)CELL_SIZE - 1.f));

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
            if (Onwall1[y][x]) {
                cell.setPosition((float)x * CELL_SIZE, (float)y * CELL_SIZE);
                cell.setFillColor(Color::Red);
                window.draw(cell);
            }
        }
    }
}


