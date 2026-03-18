#pragma once

#include "fsm.hpp"

namespace Tetris {

enum Status {
  INITIAL,
  SPAWN,
  MOVING,
  SHIFTING,
  ATTACHING,
  GAMEOVER,
  GAME_PAUSE,
  WIN
};

enum BlockType {
  FIRST_BLOCK,
  SECOND_BLOCK,
  THIRD_BLOCK,
  FOURTH_BLOCK,
  FIFTH_BLOCK,
  SIXTH_BLOCK,
  SEVENTH_BLOCK
};

#define GAME_SCORE_TETRIS_FILENAME "game_score_tetris.txt"

#define BASE_SPEED 500
constexpr int SPEED_STEP = 50;

#define MAX_LEVEL 10
#define NEW_LEVEL_SCORE 600

#define ONE_ROW_SCORE 100
#define TWO_ROW_SCORE 300
#define THREE_ROW_SCORE 700
#define FOUR_ROW_SCORE 1500

#define MAX_BLOCK_SIZE 4
} // namespace Tetris