#pragma once

#include <vector>

#include "../../../inc/defines_tetris.hpp"

namespace s21 {

// * Block structure
struct Block {
  Block();

  std::vector<std::vector<int>> shape_;
  int size_;
  int x_, y_;
  Tetris::BlockType type_;
};

class TetrisModel {
 public:
  TetrisModel();
  ~TetrisModel();

  template <typename MatrixType>
  static void fillBlock(MatrixType& block, Tetris::BlockType blockType);

  void initializeGameInfo();

  void spawn();

  bool checkCanMoveLeft(int i, int j);
  bool canMoveLeft();
  bool checkCanMoveRight(int i, int j);
  bool canMoveRight();
  bool canMoveDown();

  void moveBlock(UserAction_t action);
  void moveBlockLeft();
  void moveBlockRight();
  void moveBlockDownOneStep();

  bool canMoveFigureLeft();
  bool canMoveFigureRight();

  void moveFigureLeft();
  void moveFigureRight();

  void rotateBlock();

  bool isAttaching();
  void attachBlock();

  void checkRows();
  void checkBonusPoints(int streak);

  void processLvl();
  void processHighScore();

  void resetGame();

  // ? Adapter
  // преобразует данные блока из vector<vector<int>> с back-end в int ** для
  // front-end и соблюдения спецификации api
  void adaptBlock(Block* block);
  void updateGameInfo();

  const GameInfo_t& getGameInfo();
  Tetris::Status getState() const;
  void setState(Tetris::Status state) { state_ = state; }
  void setPause(bool value) { gameInfo_.pause = value ? 1 : 0; }
  bool isPaused() const { return gameInfo_.pause; }

  // ? DEBUG
  void printField() const;

 private:
  GameInfo_t gameInfo_;

  std::vector<std::vector<int>> field_;
  Block* currentBlock;
  Block* nextBlock;

  Tetris::Status state_;
};
}  // namespace s21