#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
using namespace sf;
using namespace std;
class Mapmulti {
private:
	int   MAP_W = 46;
	int   MAP_H = 36;
	vector <Vector2i> wall;
	vector <vector<bool>> Onwallmulti;
public:
	Mapmulti();
	Mapmulti(int r, int c) : MAP_H(r), MAP_W(c), Onwallmulti(r, vector<bool>(c, false)) {}
	void drawWall(RenderWindow& window);
	void setWall();
	bool isWall(int i, int j) const;
};