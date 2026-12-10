#pragma once 
#include "position.hpp"
#include <vector>

enum class Direction {
    Up,
    Down,
    Right,
    Left,
};
struct Snake{
    std::vector<Position> body;
    Direction direction;
    int score;
    Snake(Position depart, Direction direction, int score): body{depart}, direction{direction}, score{score} {}
};


void moveSnake(Snake& snake)
{
    for (auto i = snake.body.size(); i > 1; --i)
    {
    snake.body[i - 1] = snake.body[i - 1 - 1];
    }
    switch (snake.direction)
    {
    case Direction::Up:
        snake.body[0].y -= 1;
        break;
    case Direction::Down:
        snake.body[0].y += 1;
        break;
    case Direction::Right:
        snake.body[0].x += 1;
        break;
    case Direction::Left:
        snake.body[0].x -= 1;
        break;
    }
}