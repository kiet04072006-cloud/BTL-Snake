#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
using namespace sf;
using namespace std;
class Map3 {
private:
	int   MAP_W = 30;
	int   MAP_H = 25;
	vector <Vector2i> wall;
	vector <vector<bool>> Onwall3;
public:
	Map3(int r, int c) : MAP_H(r), MAP_W(c), Onwall3(r, vector<bool>(c, false)) {}
	void drawWall(RenderWindow& window);
	void setWall();
	bool isWall(int i, int j) const;
};