#include "SnakeModel.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>

#include "../helpers/BrickGameModelHelpers.hpp"

using namespace s21;
using namespace Snake;

// ? CTOR
SnakeModel::SnakeModel() {
  generateBaseSnake();
  generateNewApple({0, 0});

  initializeGameInfo();

  updateField();
}

SnakeModel::~SnakeModel() {
  BrickGameModelHelpers::destroyField(gameInfo_.field);
}

// ? LOGIC

void SnakeModel::moveSnake(Point directory) {
  Point newHead = snake_.front() + directory;
  if (isPointInsideSnake(newHead) || isPointOutOfBounds(newHead)) {
    if (gameInfo_.score == MAX_SCORE)
      state_ = WIN;
    else
      state_ = GAMEOVER;
  }

  if (state_ != GAMEOVER) {
    if (newHead != apple_) {
      Point tail = snake_.back();
      snake_.pop_back();
      snake_set_.erase(tail);
    } else {
      generateNewApple(directory);
      gameInfo_.score++;
      processLevel();
      processHighScore();
    }

    snake_.push_front(newHead);
    snake_set_.insert(newHead);

    updateField();
  }
}

// ? ПРОСТЫЕ ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ НЕ ОТВЕЧАЮЩИЕ ЗА ЛОГИКУ
void SnakeModel::processLevel() {
  int score = gameInfo_.score;
  gameInfo_.level = score / 20;
  gameInfo_.speed = BASE_SPEED - (gameInfo_.level * SPEED_STEP);
}

bool SnakeModel::isPointOutOfBounds(const Point p) const {
  return p.x < 0 || p.x >= FIELD_WIDTH || p.y < 0 || p.y >= FIELD_HEIGHT;
}

bool SnakeModel::isPointInsideSnake(const Point p) const {
  auto it = snake_set_.find(p);

  return it != snake_set_.end();
}

// ? функции создания игровых обьектов
void SnakeModel::generateNewApple(Point directory) {
  srand(static_cast<unsigned int>(time(nullptr)));

  int minValue = 0;
  int maxX = FIELD_WIDTH - 1;
  int maxY = FIELD_HEIGHT - 1;

  Point new_apple;

  do {
    new_apple.x = minValue + rand() % (maxX - minValue + 1);
    new_apple.y = minValue + rand() % (maxY - minValue + 1);
  } while (isPointInsideSnake(new_apple) ||
           (new_apple == (snake_.front() + directory)));

  apple_ = new_apple;
}

void SnakeModel::generateBaseSnake() {
  Point baseSnakeNode;

  for (int i = BASE_SNAKE_LENGTH; i > 0; --i) {
    baseSnakeNode = {FIELD_WIDTH / 2, FIELD_HEIGHT / 2 + i};
    snake_.push_front(baseSnakeNode);
    snake_set_.insert(baseSnakeNode);
  }
}

void SnakeModel::initializeGameInfo() {
  gameInfo_.field = BrickGameModelHelpers::generateField();
  gameInfo_.pause = false;
  gameInfo_.speed = BASE_SPEED;
  gameInfo_.score = BASE_SNAKE_LENGTH;
  gameInfo_.high_score =
      BrickGameModelHelpers::getMaxScore(GAME_SCORE_SNAKE_FILENAME);
  gameInfo_.level = 0;
  state_ = INITIAL;
}

void SnakeModel::updateField() const {
  Point p;

  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      p = {j, i};
      gameInfo_.field[i][j] = snake_set_.count(p);
    }
  }

  Point head = snake_.front();

  auto it = snake_set_.find(head);

  gameInfo_.field[it->y][it->x] = SNAKE_HEAD;

  gameInfo_.field[apple_.y][apple_.x] = APPLE;
}

// ? ГЕТТЕРЫ И СЕТТЕРЫ
Status SnakeModel::getState() const { return state_; }

// ? reset
void SnakeModel::resetGame() {
  snake_.clear();
  snake_set_.clear();
  gameInfo_.score = BASE_SNAKE_LENGTH;
  gameInfo_.level = 0;
  gameInfo_.high_score =
      BrickGameModelHelpers::getMaxScore(GAME_SCORE_SNAKE_FILENAME);

  generateBaseSnake();
  generateNewApple({0, 0});

  initializeGameInfo();

  updateField();
}

// bonus

void SnakeModel::processHighScore() {
  if (gameInfo_.score > gameInfo_.high_score) {
    std::ofstream f(GAME_SCORE_SNAKE_FILENAME);

    f << gameInfo_.score;
    gameInfo_.high_score = gameInfo_.score;

    f.close();
  }
}