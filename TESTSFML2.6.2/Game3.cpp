#include "Game3.h"
#include <cstdlib>
#include <ctime>


const int CELL_SIZE = 30;
const int GRID_W = 30;
const int GRID_H = 25;
float START_SPEED3;


Game3::Game3() : map3(GRID_H, GRID_W) {

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    headUp.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_up.png");
    headDown.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_down.png");
    headLeft.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_left.png");
    headRight.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/head_right.png");
    bodyVertical.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_vertical.png");
    bodyHorizontal.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_horizontal.png");
    AppleTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/apple.png");
    BananaTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/chuoi.png");
    WaterMelonTexture.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/duahau.jpg");
    turnDownLeft.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_bottomleft.png");
    turnDownRight.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_bottomright.png");
    turnUpLeft.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_topleft.png");
    turnUpRight.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/body_topright.png");
    tailDown.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_down.png");
    tailUp.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_up.png");
    tailLeft.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_left.png");
    tailRight.loadFromFile("C:/C++/SNAKE 31 10/TESTSFML2.6.2/Graphics/tail_right.png");
    map3.setWall();
    reset();
}
void Game3::setStartspeed(float speed) {
    START_SPEED3 = speed;
}
void Game3::reset() {
    snake.clear();
    while (true) {
        int x = std::rand() % GRID_W;
        int y = std::rand() % GRID_H;
        if (!map3.isWall(x, y) && !map3.isWall(x - 1, y) && !map3.isWall(x - 2, y) && !map3.isWall(x + 1, y) && !map3.isWall(x + 2, y)) {
            snake.push_back({ x, y });
            snake.push_back({ x - 1, y });
            snake.push_back({ x - 2, y });
            dir = Rightt;
            break;
        }
    }
    alive = true;
    moveTimer = 0.f;
    moveInterval = START_SPEED3;
    score = 0;
    placeFood();

}

void Game3::placeFood() {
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
            for (auto& s : snake) if (s == p) { onSnake = true; break; }
        }
        else {
            for (int i = 0; i < 2 && !onSnake; i++) {
                for (int j = 0; j < 2 && !onSnake; j++) {
                    for (auto& s : snake) {
                        if (s == sf::Vector2i(x + i, y + j) || map3.isWall(x + 1, y + j)) {
                            onSnake = true;
                            break;
                        }

                    }
                }
            }

        }
        if (!onSnake && !map3.isWall(x, y)) {
            food = { x, y };
            break;
        }
    }
}

void Game3::changeDirection3(Direction3 d) {
    if ((dir == Upp && d == Downn) || (dir == Downn && d == Upp) ||
        (dir == Leftt && d == Rightt) || (dir == Rightt && d == Leftt)) return;
    dir = d;
}

void Game3::update(float dt) {
    if (!alive) return;
    moveTimer += dt;
    if (moveTimer < moveInterval) return;
    moveTimer -= moveInterval;
    sf::Vector2i head = snake.front();
    sf::Vector2i newHead = head;
    switch (dir) {
    case Upp:    newHead.y -= 1; break;
    case Downn:  newHead.y += 1; break;
    case Leftt:  newHead.x -= 1; break;
    case Rightt: newHead.x += 1; break;
    }
    if (newHead.x < 0) newHead.x = GRID_W - 1;
    else if (newHead.x >= GRID_W) newHead.x = 0;

    if (newHead.y < 0) newHead.y = GRID_H - 1;
    else if (newHead.y >= GRID_H) newHead.y = 0;

    if (newHead.x < 0 || newHead.x > GRID_W || newHead.y < 0 || newHead.y > GRID_H) {
        alive = true;
    }
    else {
        if (map3.isWall(newHead.x, newHead.y)) {
            alive = false; return;
        }
    }
    for (auto& s : snake) if (s == newHead) { alive = false; return; }

    snake.push_front(newHead);

    bool eat = false;
    if (checkFood == 3) {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                if (newHead == sf::Vector2i(food.x + i, food.y + j)) {
                    eat = true;
                }
            }
        }
    }
    else {
        eat = (newHead == food);
    }
    if (eat) {
        if (checkFood == 1) {

            score += 10;
            moveInterval *= 0.95f;


        }
        if (checkFood == 2) {

            score += 15;
            moveInterval *= 0.99f;

        }
        if (checkFood == 3) {
            score += 50;
            moveInterval *= 0.95f;

        }
        placeFood();
    }
    else {
        snake.pop_back();
    }
}

void Game3::draw(sf::RenderWindow& window, sf::Font* font) {
    sf::RectangleShape cell(sf::Vector2f((float)CELL_SIZE - 1.f, (float)CELL_SIZE - 1.f));

    // Draw background grid
    //for (int x = 0; x < GRID_W; ++x)
    //    for (int y = 0; y < GRID_H; ++y) {
    //        cell.setPosition((float)x * CELL_SIZE, (float)y * CELL_SIZE);
    //        cell.setFillColor(sf::Color(18, 18, 18));
    //        window.draw(cell);
    //    }
    map3.drawWall(window);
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


    // Draw snake

    for (size_t i = 0; i < snake.size(); ++i) {
        sf::Sprite sprite;
        sf::Vector2i curr = snake[i];
        if (i == 0) {
            // head (giữ nguyên)
            if (dir == Upp) sprite.setTexture(headUp);
            else if (dir == Downn) sprite.setTexture(headDown);
            else if (dir == Leftt) sprite.setTexture(headLeft);
            else if (dir == Rightt) sprite.setTexture(headRight);
        }
        else if (i == snake.size() - 1) {
            // tail (giữ logic nhưng dùng getDirBetween)
            sf::Vector2i prev = snake[i - 1];
            sf::Vector2i d = getDirBetween(curr, prev, GRID_W, GRID_H); // curr -> prev
            if (d.x == 1) sprite.setTexture(tailRight);
            else if (d.x == -1) sprite.setTexture(tailLeft);
            else if (d.y == 1) sprite.setTexture(tailDown);
            else if (d.y == -1) sprite.setTexture(tailUp);
        }
        else {
            // body: lấy hướng từ curr tới prev và curr tới next
            sf::Vector2i prev = snake[i - 1];
            sf::Vector2i next = snake[i + 1];

            sf::Vector2i dPrev = getDirBetween(curr, prev, GRID_W, GRID_H); // curr -> prev
            sf::Vector2i dNext = getDirBetween(next, curr, GRID_W, GRID_H); // curr -> next

            // thẳng ngang
            if (dPrev.y == 0 && dNext.y == 0)
                sprite.setTexture(bodyHorizontal);
            // thẳng dọc
            else if (dPrev.x == 0 && dNext.x == 0)
                sprite.setTexture(bodyVertical);
            else {
                // khúc cua: so sánh đúng chiều từ curr
                if ((dPrev.x == 1 && dNext.y == -1) || (dNext.x == -1 && dPrev.y == 1))
                    sprite.setTexture(turnUpLeft);
                else if ((dPrev.x == 1 && dNext.y == 1) || (dNext.x == -1 && dPrev.y == -1))
                    sprite.setTexture(turnDownLeft);
                else if ((dPrev.x == -1 && dNext.y == -1) || (dNext.x == 1 && dPrev.y == 1))
                    sprite.setTexture(turnUpRight);
                else if ((dPrev.x == -1 && dNext.y == 1) || (dNext.x == 1 && dPrev.y == -1))
                    sprite.setTexture(turnDownRight);
                else {
                    // phòng vệ: nếu không khớp, fallback sang bodyHorizontal/bodyVertical
                    if (abs(dPrev.x) == 1 || abs(dNext.x) == 1) sprite.setTexture(bodyHorizontal);
                    else sprite.setTexture(bodyVertical);
                }
            }
        }

        // scale + vẽ như trước
        float scaleX = (float)CELL_SIZE / sprite.getTexture()->getSize().x;
        float scaleY = (float)CELL_SIZE / sprite.getTexture()->getSize().y;
        sprite.setScale(scaleX, scaleY);
        sprite.setPosition((float)curr.x * CELL_SIZE, (float)curr.y * CELL_SIZE);
        window.draw(sprite);
    }

    // Draw score text
    if (font) {
        sf::Text scoreText;
        if (alive) {
            scoreText.setFont(*font);
            scoreText.setCharacterSize(18);
            scoreText.setPosition(6.f, 6.f);
            scoreText.setString("Score: " + std::to_string(score));
        }
        else {
            scoreText.setFont(*font);
            scoreText.setCharacterSize(50);
            scoreText.setPosition(100.f, 720.f / 2);
            scoreText.setFillColor(sf::Color::Black);
            scoreText.setString("Score Recorded: " + std::to_string(score) + "\n[GAME OVER] Press R or Space");

        }
        window.draw(scoreText);
    }
}
