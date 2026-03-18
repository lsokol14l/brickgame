#pragma once
#include <deque>
#include <unordered_set>

#include "../../../inc/defines_snake.hpp"

namespace s21 {

struct Point {
  int x, y;

  Point() : x(0), y(0) {}

  Point(int x_, int y_) : x(x_), y(y_) {}

  bool operator==(const Point& other) const {
    return x == other.x && y == other.y;
  }

  bool operator!=(const Point& other) const { return !(*this == other); }

  Point operator+(const Point& other) const {
    return {x + other.x, y + other.y};
  }
};

struct PointHash {
  size_t operator()(const Point& p) const {
    return (std::hash<int>()(p.x) << 16) ^ std::hash<int>()(p.y);
  }
};

class SnakeModel {
 public:
  // ? CTOR
  SnakeModel();
  ~SnakeModel();

  // ? LOGIC
  void generateBaseSnake();         // STATE == SPAWN
  void moveSnake(Point directory);  // STATE == MOVE
  void resetGame();

  // ? ПРОСТЫЕ ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ НЕ ОТВЕЧАЮЩИЕ ЗА ЛОГИКУ
  bool isPointInsideSnake(const Point p) const;
  bool isPointOutOfBounds(const Point p) const;
  void generateNewApple(Point direction);
  void initializeGameInfo();
  void updateField() const;
  void processLevel();

  // bonus part 2
  void processHighScore();

  // ? ГЕТТЕРЫ И СЕТТЕРЫ
  const GameInfo_t& getGameInfo() const {
    updateField();
    return gameInfo_;
  }

  Snake::Status getState() const;
  void setState(Snake::Status state) { state_ = state; }
  void setPause(bool value) { gameInfo_.pause = value ? 1 : 0; }
  bool isPaused() const { return gameInfo_.pause; }

 private:
  std::deque<Point> snake_;
  std::unordered_set<Point, PointHash> snake_set_;

  GameInfo_t gameInfo_;
  Point apple_;

  Snake::Status state_;
};
}  // namespace s21