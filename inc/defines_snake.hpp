#ifndef __S21_SNAKE_DEFINES_H_
#define __S21_SNAKE_DEFINES_H_

#include "fsm.hpp"

namespace Snake { // * игровые аспекты

enum Status {
  INITIAL,
  MOVING,
  GAMEOVER,
  WIN,
  GAME_PAUSE,
  EXIT,
};

#define BASE_SPEED 500
constexpr int SPEED_STEP = 25;
#define BASE_SNAKE_LENGTH 4
#define APPLE 2
#define SNAKE_HEAD 11

#define MAX_SCORE 200

// ? переменные отвечающие за scale отрисовки
#define DOT_WIDTH 20
#define DOT_HEIGHT 20

// ? Увеличим ширину в 2 раза, чтобы окно выглядело нормально
#define WIDTH_SCALE 2

// ? вспомогательные структуры
#define GAME_SCORE_SNAKE_FILENAME "game_score_snake.txt"

typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;
} // namespace Snake

#endif