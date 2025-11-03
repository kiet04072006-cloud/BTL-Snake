#include "Gamemulti.h"
#include <cstdlib>
#include <ctime>


const int CELL_SIZE = 20;
const int GRID_W = 46;
const int GRID_H = 36;
float START_SPEED = 0.12f;


Gamemulti::Gamemulti() : mapmulti(GRID_H, GRID_W) {

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    //ANHRAN1
    headUp1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_up.png");
    headDown1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_down.png");
    headLeft1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_left.png");
    headRight1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_right.png");
    bodyVertical1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_vertical.png");
    bodyHorizontal1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_horizontal.png");
    turnDownLeft1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_bottomleft.png");
    turnDownRight1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_bottomright.png");
    turnUpLeft1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_topleft.png");
    turnUpRight1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_topright.png");
    tailDown1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_down.png");
    tailUp1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_up.png");
    tailLeft1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_left.png");
    tailRight1.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_right.png");
	//ANHRAN2
    headUp2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001headup.png");
    headDown2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001headdown.png");
    headLeft2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001headleft.png");
    headRight2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001headright.png");
    bodyVertical2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodyvertical.png");
    bodyHorizontal2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodyhorizontal.png");
    turnDownLeft2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodybottomleft.png");
    turnDownRight2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodybottomright.png");
    turnUpLeft2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodytopleft.png");
    turnUpRight2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001bodytopright.png");
    tailDown2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001taildown.png");
    tailUp2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001tailup.png");
    tailLeft2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001tailleft.png");
    tailRight2.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/001tailright.png");
    //ANHMOI
    AppleTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/apple.png");
    BananaTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/chuoi.png");
    WaterMelonTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/duahau.jpg");
    mapmulti.setWall();
    reset();
}
void Gamemulti::reset() {
    snake1.clear();
    snake2.clear();
    while (true) {
        int x = 3;
        int y = 13;
        snake1.push_back({ x, y });
        snake1.push_back({ x - 1, y });
        snake1.push_back({ x - 2, y });
        dir1 = S;
        break;
    }
    while (true) {
        int x = 46-4;
        int y = 13;
		snake2.push_back({ x, y });
        snake2.push_back({ x + 1, y });
        snake2.push_back({ x + 2, y });
        dir2 = Left;
		break;
    }
    alive1 = true;
    alive2 = true;
    moveTimer = 0.f;
    moveInterval = START_SPEED;
    score1 = 0;
    score2 = 0;
    placeFood();

}

void Gamemulti::placeFood() {
    while (true) {
        int check = rand() % 2;
        checkFood = check + 1;
        int x, y;
        if (check == 2) {
            x = std::rand() % (GRID_W - 1);
            y = std::rand() % (GRID_H - 1);
        }
        else {
            x = std::rand() % GRID_W;
            y = std::rand() % GRID_H;
        }
        sf::Vector2i p{ x, y };
        bool onSnake = false;
        if (check == 0 || check == 1) {
            for (auto& s : snake1) if (s == p) { onSnake = true; break; }
			for (auto& s : snake2) if (s == p) { onSnake = true; break; }
        }
        else {
            for (int i = 0; i < 2 && !onSnake; i++) {
                for (int j = 0; j < 2 && !onSnake; j++) {
                    for (auto& s : snake1) {
                        if (s == sf::Vector2i(x + i, y + j) || mapmulti.isWall(x + 1, y + j)) {
                            onSnake = true;
                            break;
                        }

                    }
                    for (auto& s : snake2) {
                        if (s == sf::Vector2i(x + i, y + j) || mapmulti.isWall(x + 1, y + j)) {
                            onSnake = true;
                            break;
                        }

                    }
                }
            }

        }
        if (!onSnake && !mapmulti.isWall(x, y)) {
            food = { x, y };
            break;
        }
    }
}

void Gamemulti::changeDirectionsnake1(Directionsnake1 d) {
    if ((dir1 == W && d == S) || (dir1 == S && d == W) ||
        (dir1 == A && d == D) || (dir1 == D && d == A)) return;
    dir1 = d;
}
void Gamemulti::changeDirectionsnake2(Directionsnake2 d) {
    if ((dir2 == Up && d == Down) || (dir2 == Down && d == Up) ||
        (dir2 == Left && d == Right) || (dir2 == Right && d == Left)) return;
    dir2 = d;
}

void Gamemulti::update(float dt) {
    if (!alive1||!alive2) return;
    moveTimer += dt;
    if (moveTimer < moveInterval) return;
    moveTimer -= moveInterval;
    sf::Vector2i head1 = snake1.front();
    sf::Vector2i newHead1 = head1;
	sf::Vector2i head2 = snake2.front();
	sf::Vector2i newHead2 = head2;
    switch (dir1) {
    case W:    newHead1.y -= 1; break;
    case S:  newHead1.y += 1; break;
    case A:  newHead1.x -= 1; break;
    case D: newHead1.x += 1; break;
    }
    if (newHead1.x < 0) newHead1.x = GRID_W - 1;
    else if (newHead1.x >= GRID_W) newHead1.x = 0;

    if (newHead1.y < 0) newHead1.y = GRID_H - 1;
    else if (newHead1.y >= GRID_H) newHead1.y = 0;

    if (newHead1.x < 0 || newHead1.x > GRID_W || newHead1.y < 0 || newHead1.y > GRID_H) {
        alive1 = true;
    }
    else {
        if (mapmulti.isWall(newHead1.x, newHead1.y)) {
            alive1 = false; return;
        }
    }
    for (auto& s : snake1) if (s == newHead1) { alive1 = false; return; }
	for (auto& s : snake2) if (s == newHead1) { alive1 = false; return; }
    snake1.push_front(newHead1);
    switch (dir2) {
	case Up:    newHead2.y -= 1; break;
	case Down:  newHead2.y += 1; break;
	case Left:  newHead2.x -= 1; break;
	case Right: newHead2.x += 1; break;
    }
	if (newHead2.x < 0) newHead2.x = GRID_W - 1;
	else if (newHead2.x >= GRID_W) newHead2.x = 0;

	if (newHead2.y < 0) newHead2.y = GRID_H - 1;
	else if (newHead2.y >= GRID_H) newHead2.y = 0;
	if (newHead2.x < 0 || newHead2.x > GRID_W || newHead2.y < 0 || newHead2.y > GRID_H) {
		alive2 = true;
	}
	else {
		if (mapmulti.isWall(newHead2.x, newHead2.y)) {
			alive2 = false; return;
		}
	}
	for (auto& s : snake2) if (s == newHead2) { alive2 = false; return; }
	for (auto& s : snake1) if (s == newHead2) { alive2 = false; return; }
	snake2.push_front(newHead2);

    bool eat1 = false;
	bool eat2= false;
    if (checkFood == 3) {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                if (newHead1 == sf::Vector2i(food.x + i, food.y + j)) {
                    eat1 = true;
                }
                if (newHead2 == sf::Vector2i(food.x + i, food.y + j)) {
                    eat2 = true;
                }
            }
        }
    }
    else {
        eat1 = (newHead1 == food);
		eat2 = (newHead2 == food);

    }
    if (eat1) {
        if (checkFood == 1) {
            score1 += 10;
            moveInterval *= 0.95f;

        }
        if (checkFood == 2) {

            score1 += 15;
            moveInterval *= 0.99f;

        }
        if (checkFood == 3) {
            score1 += 50;
            moveInterval *= 0.95f;

        }
        placeFood();
    }
    else {
        snake1.pop_back();
    }
    if (eat2) {
        if (checkFood == 1) {
            score2 += 10;
            moveInterval *= 0.95f;

        }
        if (checkFood == 2) {

            score2 += 15;
            moveInterval *= 0.99f;

        }
        if (checkFood == 3) {
            score2 += 50;
            moveInterval *= 0.95f;

        }
        placeFood();
    }
    else {
        snake2.pop_back();
    }
    
}

void Gamemulti::draw(sf::RenderWindow& window, sf::Font* font) {
    sf::RectangleShape cell(sf::Vector2f((float)CELL_SIZE - 1.f, (float)CELL_SIZE - 1.f));
    mapmulti.drawWall(window);
    // Draw food
    sf::Sprite foodsprite;
    if (checkFood == 1) {
        foodsprite.setTexture(AppleTexture);
        float scaleX = (float)CELL_SIZE / foodsprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE / foodsprite.getTexture()->getSize().y;
        foodsprite.setScale(scaleX, scaleY);
    }
    if (checkFood == 2) {
        foodsprite.setTexture(BananaTexture);
        float scaleX = (float)CELL_SIZE / foodsprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE / foodsprite.getTexture()->getSize().y;
        foodsprite.setScale(scaleX, scaleY);
    }
    if (checkFood == 3) {
        foodsprite.setTexture(WaterMelonTexture);
        float scaleX = (float)CELL_SIZE * 2 / foodsprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE * 2 / foodsprite.getTexture()->getSize().y;
        foodsprite.setScale(scaleX, scaleY);
    }

    foodsprite.setPosition((float)this->food.x * CELL_SIZE, (float)this->food.y * CELL_SIZE);
    window.draw(foodsprite);


    // Draw snake 1

    for (size_t i = 0; i < snake1.size(); ++i) {
        sf::Sprite sprite;
        sf::Vector2i curr1 = snake1[i];
        if (i == 0) {
            // head (giữ nguyên)
            if (dir1 == W) sprite.setTexture(headUp1);
            else if (dir1 == S) sprite.setTexture(headDown1);
            else if (dir1== A) sprite.setTexture(headLeft1);
            else if (dir1 == D) sprite.setTexture(headRight1);
        }
        else if (i == snake1.size() - 1) {
            // tail (giữ logic nhưng dùng getDirBetween)
            sf::Vector2i prev1 = snake1[i - 1];
            sf::Vector2i d = getDirBetween(curr1, prev1, GRID_W, GRID_H); // curr -> prev
            if (d.x == 1) sprite.setTexture(tailRight1);
            else if (d.x == -1) sprite.setTexture(tailLeft1);
            else if (d.y == 1) sprite.setTexture(tailDown1);
            else if (d.y == -1) sprite.setTexture(tailUp1);
        }
        else {
            // body: lấy hướng từ curr tới prev và curr tới next
            sf::Vector2i prev1 = snake1[i - 1];
            sf::Vector2i next1 = snake1[i + 1];

            sf::Vector2i dPrev1= getDirBetween(curr1, prev1, GRID_W, GRID_H); // curr -> prev
            sf::Vector2i dNext1 = getDirBetween(next1, curr1, GRID_W, GRID_H); // curr -> next

            // thẳng ngang
            if (dPrev1.y == 0 && dNext1.y == 0)
                sprite.setTexture(bodyHorizontal1);
            // thẳng dọc
            else if (dPrev1.x == 0 && dNext1.x == 0)
                sprite.setTexture(bodyVertical1);
            else {
                // khúc cua: so sánh đúng chiều từ curr
                if ((dPrev1.x == 1 && dNext1.y == -1) || (dNext1.x == -1 && dPrev1.y == 1))
                    sprite.setTexture(turnUpLeft1);
                else if ((dPrev1.x == 1 && dNext1.y == 1) || (dNext1.x == -1 && dPrev1.y == -1))
                    sprite.setTexture(turnDownLeft1);
                else if ((dPrev1.x == -1 && dNext1.y == -1) || (dNext1.x == 1 && dPrev1.y == 1))
                    sprite.setTexture(turnUpRight1);
                else if ((dPrev1.x == -1 && dNext1.y == 1) || (dNext1.x == 1 && dPrev1.y == -1))
                    sprite.setTexture(turnDownRight1);
                else {
                    // phòng vệ: nếu không khớp, fallback sang bodyHorizontal/bodyVertical
                    if (abs(dPrev1.x) == 1 || abs(dNext1.x) == 1) sprite.setTexture(bodyHorizontal1);
                    else sprite.setTexture(bodyVertical1);
                }
            }
        }
        // scale + vẽ như trước
        float scaleX = (float)CELL_SIZE / sprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE / sprite.getTexture()->getSize().y;
        sprite.setScale(scaleX, scaleY);
        sprite.setPosition((float)curr1.x * CELL_SIZE, (float)curr1.y * CELL_SIZE);
        window.draw(sprite);
    }

	// Draw snake 2
    for (size_t i = 0; i < snake2.size(); ++i) {
        sf::Sprite sprite;
        sf::Vector2i curr2 = snake2[i];
        if (i == 0) {
            // head
            if (dir2 == Up) sprite.setTexture(headUp2);
            else if (dir2 == Down) sprite.setTexture(headDown2);
            else if (dir2 == Left) sprite.setTexture(headLeft2);
            else if (dir2 == Right) sprite.setTexture(headRight2);
        }
        else if (i == snake2.size() - 1) {
            // tail
            sf::Vector2i prev2 = snake2[i - 1];
            sf::Vector2i d = getDirBetween(curr2, prev2, GRID_W, GRID_H); // curr -> prev
            if (d.x == 1) sprite.setTexture(tailRight2);
            else if (d.x == -1) sprite.setTexture(tailLeft2);
            else if (d.y == 1) sprite.setTexture(tailDown2);
            else if (d.y == -1) sprite.setTexture(tailUp2);
        }
        else {
            // body
            sf::Vector2i prev2 = snake2[i - 1];
            sf::Vector2i next2 = snake2[i + 1];
            sf::Vector2i dPrev2 = getDirBetween(curr2, prev2, GRID_W, GRID_H); // curr -> prev
            sf::Vector2i dNext2 = getDirBetween(next2, curr2, GRID_W, GRID_H); // curr -> next
            // thẳng ngang
            if (dPrev2.y == 0 && dNext2.y == 0)
                sprite.setTexture(bodyHorizontal2);
            // thẳng dọc
            else if (dPrev2.x == 0 && dNext2.x == 0)
                sprite.setTexture(bodyVertical2);
            else {
                // khúc cua
                if ((dPrev2.x == 1 && dNext2.y == -1) || (dNext2.x == -1 && dPrev2.y == 1))
                    sprite.setTexture(turnUpLeft2);
                else if ((dPrev2.x == 1 && dNext2.y == 1) || (dNext2.x == -1 && dPrev2.y == -1))
                    sprite.setTexture(turnDownLeft2);
				else if ((dPrev2.x == -1 && dNext2.y == -1) || (dNext2.x == 1 && dPrev2.y == 1))
                    sprite.setTexture(turnUpRight2);
                else if ((dPrev2.x == -1 && dNext2.y == 1) || (dNext2.x == 1 && dPrev2.y == -1))
                    sprite.setTexture(turnDownRight2);
                else {
                    // phòng vệ: nếu không khớp, fallback sang bodyHorizontal/bodyVertical
                    if (abs(dPrev2.x) == 1 || abs(dNext2.x) == 1) sprite.setTexture(bodyHorizontal2);
                    else sprite.setTexture(bodyVertical2);
                }
            }
        }
        // scale + vẽ như trước
        float scaleX = (float)CELL_SIZE / sprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE / sprite.getTexture()->getSize().y;
        sprite.setScale(scaleX, scaleY);
        sprite.setPosition((float)curr2.x * CELL_SIZE, (float)curr2.y * CELL_SIZE);
		window.draw(sprite);
    }

    // Draw score1 text
    if (font) {
        sf::Text scoreText1;
        sf::Text scoreText2;
		sf::Text gameOverText;
        if (alive1 && alive2 ) {
            scoreText1.setFont(*font);
            scoreText2.setFont(*font);

            scoreText1.setFillColor(sf::Color::Black);
            scoreText2.setFillColor(sf::Color::Black);
			
            scoreText1.setCharacterSize(25);
            scoreText1.setPosition(25.f, 0.f);
            scoreText1.setString("Score: " + std::to_string(score1));

            scoreText2.setCharacterSize(25);
            scoreText2.setPosition(800.f, 0.f);
            scoreText2.setString("Score: " + std::to_string(score2));
        }
        else {
            gameOverText.setFont(*font);
            gameOverText.setCharacterSize(50);
            gameOverText.setPosition(100.f, 720.f / 2);
            gameOverText.setFillColor(sf::Color::Black);
            gameOverText.setString("Score1 Recorded: " + std::to_string(score1) + "\nScore2 Recorded: "+ std:: to_string(score2)+ "\n[GAME OVER] Press R or Space");
		}
        window.draw(scoreText1);
		window.draw(scoreText2);
		window.draw(gameOverText);
    }
}
