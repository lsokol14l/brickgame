#include "TetrisModel.hpp"

#include <fstream>
#include <iostream>
#include <random>

#include "../helpers/BrickGameModelHelpers.hpp"

using namespace s21;
using namespace Tetris;

std::random_device rd;
std::default_random_engine gen(rd());
std::uniform_int_distribution<int> dist(FIRST_BLOCK, SEVENTH_BLOCK);

// CTOR
TetrisModel::TetrisModel() {
  field_ = std::vector<std::vector<int>>(FIELD_HEIGHT + 1,
                                         std::vector<int>(FIELD_WIDTH));
  for (int i = 0; i < FIELD_WIDTH; ++i) field_[FIELD_HEIGHT][i] = 1;

  currentBlock = nullptr;
  nextBlock = new Block();

  initializeGameInfo();

  spawn();

  state_ = INITIAL;
}

TetrisModel::~TetrisModel() {
  BrickGameModelHelpers::destroyField(gameInfo_.field);
  BrickGameModelHelpers::free_matrix(gameInfo_.next, MAX_BLOCK_SIZE);
  delete nextBlock;
  delete currentBlock;
}

Block::Block() {
  int randomBlockType = dist(gen);

  BlockType generatedType = static_cast<BlockType>(randomBlockType);

  if (generatedType == FIRST_BLOCK)
    size_ = 4;
  else if (generatedType == FOURTH_BLOCK)
    size_ = 2;
  else
    size_ = 3;

  x_ = FIELD_WIDTH / 2 - size_ / 2;
  y_ = 0;

  shape_ = std::vector<std::vector<int>>(size_, std::vector<int>(size_));
  TetrisModel::fillBlock(shape_, generatedType);

  type_ = generatedType;
}

// ? Логика

bool TetrisModel::checkCanMoveLeft(int i, int j) {
  bool canMoveLeft = true;

  int newX = currentBlock->x_ + j - 1;
  int y = currentBlock->y_ + i;

  if (newX < 0 || (y < FIELD_HEIGHT && field_[y][newX])) {
    canMoveLeft = false;
  }

  return canMoveLeft;
}

bool TetrisModel::canMoveLeft() {
  bool canMoveLeft = true;

  for (int i = 0; i < currentBlock->size_; i++) {
    for (int j = 0; j < currentBlock->size_; j++) {
      if (currentBlock->shape_[i][j] && !checkCanMoveLeft(i, j))
        canMoveLeft = false;
    }
  }
  return canMoveLeft;
}

bool TetrisModel::checkCanMoveRight(int i, int j) {
  bool canMoveRight = true;

  int newX = currentBlock->x_ + j + 1;
  int y = currentBlock->y_ + i;

  if (newX >= FIELD_WIDTH || (y < FIELD_HEIGHT && field_[y][newX])) {
    canMoveRight = false;
  }

  return canMoveRight;
}

bool TetrisModel::canMoveRight() {
  bool canMoveRight = true;

  for (int i = 0; i < currentBlock->size_; i++) {
    for (int j = 0; j < currentBlock->size_; j++) {
      if (currentBlock->shape_[i][j] && !checkCanMoveRight(i, j))
        canMoveRight = false;
    }
  }
  return canMoveRight;
}

void TetrisModel::moveBlock(UserAction_t action) {
  if (action == Left) {
    if (canMoveLeft())
      moveBlockLeft();
    else if (canMoveFigureLeft())
      moveFigureLeft();
  } else if (action == Right) {
    if (canMoveRight())
      moveBlockRight();
    else if (canMoveFigureRight())
      moveFigureRight();
  }
  // * SPEED_DOWN
  else if (action == Down) {
    while (!isAttaching()) {
      moveBlockDownOneStep();
    }
  }
}

void TetrisModel::moveBlockDownOneStep() {
  if (isAttaching()) {
    attachBlock();
  } else
    currentBlock->y_++;
}

bool TetrisModel::canMoveDown() {
  bool canMoveDown = true;

  int size_ = currentBlock->size_;

  for (int i = 0; i < size_; i++) {
    for (int j = 0; j < size_; j++) {
      if (currentBlock->shape_[i][j] &&
          gameInfo_.field[i + currentBlock->y_ + 1][j + currentBlock->x_])
        canMoveDown = false;
    }
  }

  return canMoveDown;
}

bool TetrisModel::canMoveFigureLeft() {
  bool canMoveFigureLeft = 1;

  if (currentBlock->x_ != 0)
    canMoveFigureLeft = 0;
  else {
    for (int i = 0; i < currentBlock->size_; i++) {
      if (currentBlock->shape_[i][0]) canMoveFigureLeft = 0;
    }
  }

  return canMoveFigureLeft;
}

bool TetrisModel::canMoveFigureRight() {
  int canMoveFigureRight = 1;

  int x = currentBlock->x_;
  int size_ = currentBlock->size_;

  if (x != FIELD_WIDTH - size_)
    canMoveFigureRight = 0;
  else {
    for (int i = 0; i < size_; i++) {
      if (currentBlock->shape_[i][size_ - 1]) canMoveFigureRight = 0;
    }
  }

  return canMoveFigureRight;
}

void TetrisModel::moveFigureLeft() {
  // сдвигаем фигуру на 1 влево
  for (int j = 0; j < currentBlock->size_ - 1; j++) {
    for (int i = 0; i < currentBlock->size_; i++) {
      currentBlock->shape_[i][j] = currentBlock->shape_[i][j + 1];
    }
  }
  // зануляем последнюю строку
  for (int i = 0; i < currentBlock->size_; i++) {
    currentBlock->shape_[i][currentBlock->size_ - 1] = 0;
  }
}

void TetrisModel::moveFigureRight() {
  int size_ = currentBlock->size_;

  // сдвигаем фигуру на 1 вправо
  for (int j = size_ - 1; j >= 1; j--) {
    for (int i = 0; i < size_; i++) {
      currentBlock->shape_[i][j] = currentBlock->shape_[i][j - 1];
    }
  }
  // зануляем первую строку
  for (int i = 0; i < size_; i++) {
    currentBlock->shape_[i][0] = 0;
  }
}

void TetrisModel::moveBlockLeft() { currentBlock->x_ -= 1; }
void TetrisModel::moveBlockRight() { currentBlock->x_ += 1; }

void TetrisModel::rotateBlock() {
  const int size_ = currentBlock->size_;

  std::vector<std::vector<int>> rotated(size_, std::vector<int>(size_, 0));

  for (int i = 0; i < size_; i++) {
    for (int j = 0; j < size_; j++) {
      rotated[j][size_ - 1 - i] = currentBlock->shape_[i][j];
    }
  }

  bool canRotate = true;
  for (int i = 0; i < size_ && canRotate; i++) {
    for (int j = 0; j < size_ && canRotate; j++) {
      if (rotated[i][j]) {
        int y = currentBlock->y_ + i;
        int x = currentBlock->x_ + j;

        if (x < 0 || x >= FIELD_WIDTH || y < 0 || y >= FIELD_HEIGHT ||
            field_[y][x]) {
          canRotate = false;
        }
      }
    }
  }

  if (canRotate) {
    for (int i = 0; i < size_; i++) {
      for (int j = 0; j < size_; j++) {
        currentBlock->shape_[i][j] = rotated[i][j];
      }
    }
  }
}

void TetrisModel::initializeGameInfo() {
  gameInfo_.field =
      BrickGameModelHelpers::generateMatrix(FIELD_HEIGHT, FIELD_WIDTH);
  gameInfo_.next =
      BrickGameModelHelpers::generateMatrix(MAX_BLOCK_SIZE, MAX_BLOCK_SIZE);
  adaptBlock(nextBlock);
  gameInfo_.score = 0;
  gameInfo_.high_score =
      BrickGameModelHelpers::getMaxScore(GAME_SCORE_TETRIS_FILENAME);
  gameInfo_.level = 0;
  gameInfo_.speed = BASE_SPEED;
  gameInfo_.pause = false;
}

void TetrisModel::resetGame() {
  for (auto& row : field_) {
    for (auto& cell : row) {
      cell = 0;
    }
  }
  for (int i = 0; i < FIELD_WIDTH; ++i) field_[FIELD_HEIGHT][i] = 1;

  gameInfo_.score = 0;
  gameInfo_.level = 0;
  gameInfo_.high_score =
      BrickGameModelHelpers::getMaxScore(GAME_SCORE_TETRIS_FILENAME);
  gameInfo_.speed = BASE_SPEED;

  spawn();

  updateGameInfo();
}

void TetrisModel::spawn() {
  delete currentBlock;
  currentBlock = nextBlock;
  nextBlock = new Block();

  state_ = MOVING;

  if (isAttaching()) state_ = GAMEOVER;
}

bool TetrisModel::isAttaching() {
  bool isAttaching = false;

  int size_ = currentBlock->size_;

  for (int i = 0; i < size_; i++) {
    for (int j = 0; j < size_; j++) {
      if (currentBlock->shape_[i][j] &&
          field_[i + currentBlock->y_ + 1][j + currentBlock->x_])
        isAttaching = true;
    }
  }

  return isAttaching;
}

void TetrisModel::printField() const {
  std::cout << "=== TETRIS FIELD ===" << std::endl;
  std::cout << "Score: " << gameInfo_.score << " Level: " << gameInfo_.level
            << std::endl;
  std::cout << std::endl;

  // Верхняя граница
  std::cout << "┌";
  for (int j = 0; j < FIELD_WIDTH; ++j) std::cout << "──";
  std::cout << "┐" << std::endl;

  // Поле с текущим блоком
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    std::cout << "│";
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      // Проверяем, находится ли здесь часть текущего блока
      bool isCurrentBlock = false;
      if (currentBlock) {
        for (int bi = 0; bi < currentBlock->size_; ++bi) {
          for (int bj = 0; bj < currentBlock->size_; ++bj) {
            if (currentBlock->shape_[bi][bj] && currentBlock->y_ + bi == i &&
                currentBlock->x_ + bj == j) {
              isCurrentBlock = true;
              std::cout << "██";  // Текущий блок
              break;
            }
          }
          if (isCurrentBlock) break;
        }
      }

      if (!isCurrentBlock) {
        if (field_[i][j]) {
          std::cout << "▓▓";  // Зафиксированные блоки
        } else {
          std::cout << "  ";  // Пустое место
        }
      }
    }
    std::cout << "│" << std::endl;
  }

  // Нижняя граница
  std::cout << "└";
  for (int j = 0; j < FIELD_WIDTH; ++j) std::cout << "──";
  std::cout << "┘" << std::endl;

  // Следующий блок
  std::cout << "Next block:" << std::endl;
  if (nextBlock) {
    for (int i = 0; i < nextBlock->size_; ++i) {
      for (int j = 0; j < nextBlock->size_; ++j) {
        std::cout << (nextBlock->shape_[i][j] ? "██" : "  ");
      }
      std::cout << std::endl;
    }
  }
  std::cout << "====================" << std::endl << std::endl;
}

void TetrisModel::attachBlock() {
  int size_ = currentBlock->size_;

  for (int i = 0; i < size_; i++) {
    for (int j = 0; j < size_; j++) {
      if (currentBlock->shape_[i][j]) {
        field_[currentBlock->y_ + i][currentBlock->x_ + j] =
            currentBlock->shape_[i][j];
      }
    }
  }

  checkRows();

  processLvl();
  processHighScore();

  spawn();
}

void TetrisModel::checkRows() {
  int streak = 0;
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    int block_in_row = 0;

    for (int j = 0; j < FIELD_WIDTH; j++) block_in_row += field_[i][j] ? 1 : 0;

    if (block_in_row == FIELD_WIDTH) {
      streak++;
      BrickGameModelHelpers::clearRow(field_, i);
      BrickGameModelHelpers::shiftMatrix(field_, i);
    }
  }
  checkBonusPoints(streak);
  updateGameInfo();
}

void TetrisModel::checkBonusPoints(int streak) {
  if (streak == 1) {
    gameInfo_.score += ONE_ROW_SCORE;
  } else if (streak == 2) {
    gameInfo_.score += TWO_ROW_SCORE;
  } else if (streak == 3) {
    gameInfo_.score += THREE_ROW_SCORE;
  } else if (streak == 4) {
    gameInfo_.score += FOUR_ROW_SCORE;
  }
}

void TetrisModel::processLvl() {
  int score = gameInfo_.score;
  int lvl = score / 600 + 1;
  gameInfo_.level = lvl;
}

void TetrisModel::processHighScore() {
  if (gameInfo_.score > gameInfo_.high_score) {
    std::ofstream f(GAME_SCORE_TETRIS_FILENAME);

    f << gameInfo_.score;
    gameInfo_.high_score = gameInfo_.score;

    f.close();
  }
}

template <typename MatrixType>
void TetrisModel::fillBlock(MatrixType& block, BlockType blockType) {
  if (blockType == FIRST_BLOCK) {
    block[0][0] = 1;
    block[0][1] = 1;
    block[0][2] = 1;
    block[0][3] = 1;
  } else if (blockType == SECOND_BLOCK) {
    block[1][0] = 2;
    block[2][0] = 2;
    block[2][1] = 2;
    block[2][2] = 2;
  } else if (blockType == THIRD_BLOCK) {
    block[1][2] = 3;
    block[2][0] = 3;
    block[2][1] = 3;
    block[2][2] = 3;
  } else if (blockType == FOURTH_BLOCK) {
    block[0][0] = 4;
    block[0][1] = 4;
    block[1][0] = 4;
    block[1][1] = 4;
  } else if (blockType == FIFTH_BLOCK) {
    block[1][1] = 5;
    block[1][2] = 5;
    block[2][0] = 5;
    block[2][1] = 5;
  } else if (blockType == SIXTH_BLOCK) {
    block[1][1] = 6;
    block[2][0] = 6;
    block[2][1] = 6;
    block[2][2] = 6;
  } else if (blockType == SEVENTH_BLOCK) {
    block[1][1] = 7;
    block[1][0] = 7;
    block[2][1] = 7;
    block[2][2] = 7;
  }
}

void TetrisModel::adaptBlock(Block* Block) {
  BrickGameModelHelpers::clearMatrix(gameInfo_.next, MAX_BLOCK_SIZE);
  fillBlock(gameInfo_.next, Block->type_);
}

// ? Adapter
void TetrisModel::updateGameInfo() {
  // updateField()
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      gameInfo_.field[i][j] = field_[i][j];
    }
  }

  // drawBlock()
  for (int i = 0; i < currentBlock->size_; ++i) {
    for (int j = 0; j < currentBlock->size_; ++j) {
      if (currentBlock->shape_[i][j]) {
        int fieldY = currentBlock->y_ + i;
        int fieldX = currentBlock->x_ + j;

        if (fieldY >= 0 && fieldY < FIELD_HEIGHT && fieldX >= 0 &&
            fieldX < FIELD_WIDTH)
          gameInfo_.field[fieldY][fieldX] = currentBlock->shape_[i][j];
      }
    }
  }

  // updateNextBlock()
  adaptBlock(nextBlock);
}

// ? Геттеры и сеттеры
Tetris::Status TetrisModel::getState() const { return state_; }

const GameInfo_t& TetrisModel::getGameInfo() {
  updateGameInfo();
  return gameInfo_;
}