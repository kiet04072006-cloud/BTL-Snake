#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Map3.h"
using namespace sf;
using namespace std;

const int	CELL_SIZE = 30;
const int   MAP_W = 30;
const int   MAP_H = 25;

void Map3::setWall() {
    for (int i = 0; i < MAP_H; i++)
        for (int j = 0; j < MAP_W; j++)
            Onwall3[i][j] = 0;

    int size = std::min(MAP_W, MAP_H) - 4;
    if (size % 2 == 1) size--;
    int left = (MAP_W - size) / 2;
    int top = (MAP_H - size) / 2;
    int right = left + size - 1;
    int bottom = top + size - 1;

    int gap = 3;
    int ring = 0;

    while (left <= right && top <= bottom)
    {
        if (right - left + 1 <= 10 || bottom - top + 1 <= 10)
            break;

        // Vẽ 4 cạnh
        for (int j = left; j <= right; ++j)
            Onwall3[top][j] = 1;
        for (int i = top; i <= bottom; ++i)
            Onwall3[i][right] = 1;
        for (int j = right; j >= left; --j)
            Onwall3[bottom][j] = 1;
        if (top + gap < bottom)
            for (int i = bottom - 1; i > top + gap; --i)
                Onwall3[i][left] = 1;

        // 🔹 Mở góc dưới phải ở vòng thứ hai (đủ cho rắn 30x30 đi qua)
        if (ring == 1) {
            for (int dy = 0; dy < 3; ++dy)     // cao 3 ô
                for (int dx = 0; dx < 3; ++dx) // rộng 3 ô
                    if (bottom - dy >= 0 && right - dx >= 0)
                        Onwall3[bottom - dy][right - dx] = 0;
        }

        left += (gap + 1);
        top += (gap + 1);
        right -= (gap + 1);
        bottom -= (gap + 1);
        ring++;
    }

    // 🔸 Khối tâm 4x4
    int centerX = MAP_W / 2;
    int centerY = MAP_H / 2;
    int innerSize = 4;
    int startY = centerY - innerSize / 2;
    int startX = centerX - innerSize / 2;

    for (int i = startY; i < startY + innerSize; ++i)
        for (int j = startX; j < startX + innerSize; ++j)
            if (i >= 0 && i < MAP_H && j >= 0 && j < MAP_W)
                Onwall3[i][j] = 1;
}





bool Map3::isWall(int x, int y) const {
    if (x >= 0 && x < MAP_W && y >= 0 && y < MAP_H)
        return Onwall3[y][x];
    return false;
}


void Map3::drawWall(RenderWindow& window) {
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
            if (Onwall3[y][x]) {
                cell.setPosition((float)x * CELL_SIZE, (float)y * CELL_SIZE);
                cell.setFillColor(Color::Red);
                window.draw(cell);
            }
        }
    }
}


