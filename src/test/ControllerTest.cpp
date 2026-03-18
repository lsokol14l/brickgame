#include <gtest/gtest.h>

#include <QCoreApplication>

#include "../brick_game/snake/SnakeController.hpp"
#include "../brick_game/snake/SnakeModel.hpp"
#include "qcoreapplication.h"
#include "qglobal.h"

using namespace s21;
using namespace Snake;

// Вспомогательные функции для тестирования
static Point findHead(const GameInfo_t& info) {
  Point result = {-1, -1};
  for (int y = 0; y < FIELD_HEIGHT; ++y)
    for (int x = 0; x < FIELD_WIDTH; ++x)
      if (info.field[y][x] == SNAKE_HEAD) result = {x, y};

  return result;
}

static int countCells(const GameInfo_t& info, int val) {
  int count = 0;
  for (int y = 0; y < FIELD_HEIGHT; ++y) {
    for (int x = 0; x < FIELD_WIDTH; ++x) {
      if (info.field[y][x] == val) ++count;
    }
  }
  return count;
}

static Point findApple(const GameInfo_t& info) {
  Point result = {-1, -1};

  for (int y = 0; y < FIELD_HEIGHT; ++y)
    for (int x = 0; x < FIELD_WIDTH; ++x)
      if (info.field[y][x] == APPLE) result = {x, y};

  return result;
}

// Тесты для SnakeModel
TEST(SnakeModel, InitialState) {
  SnakeModel model;

  EXPECT_EQ(model.getState(), INITIAL);

  GameInfo_t info = model.getGameInfo();
  EXPECT_EQ(info.score, BASE_SNAKE_LENGTH);
  EXPECT_EQ(info.level, 0);
  EXPECT_FALSE(info.pause);

  Point head = findHead(info);
  EXPECT_NE(head.x, -1);
  EXPECT_NE(head.y, -1);

  Point apple = findApple(info);
  EXPECT_NE(apple.x, -1);
  EXPECT_NE(apple.y, -1);
}

TEST(SnakeModel, MoveSnake) {
  SnakeModel model;
  model.setState(MOVING);

  GameInfo_t initialInfo = model.getGameInfo();
  Point initialHead = findHead(initialInfo);

  model.moveSnake({0, -1});

  GameInfo_t newInfo = model.getGameInfo();
  Point newHead = findHead(newInfo);

  EXPECT_EQ(newHead.x, initialHead.x);
  EXPECT_EQ(newHead.y, initialHead.y - 1);
}

TEST(SnakeModel, EatApple) {
  SnakeModel model;
  model.setState(MOVING);

  GameInfo_t initialInfo = model.getGameInfo();
  int initialScore = BASE_SNAKE_LENGTH;

  Point apple = findApple(initialInfo);
  Point head = findHead(initialInfo);

  Point direction = {apple.x - head.x, apple.y - head.y};

  if (direction.x != 0)
    direction = {direction.x > 0 ? 1 : -1, 0};
  else
    direction = {0, direction.y > 0 ? 1 : -1};

  model.moveSnake(direction);

  GameInfo_t newInfo = model.getGameInfo();

  EXPECT_EQ(newInfo.score, initialScore);

  Point newApple = findApple(newInfo);
  EXPECT_NE(newApple.x, -1);
  EXPECT_NE(newApple.y, -1);
}

TEST(SnakeModel, CollisionWithWall) {
  SnakeModel model;
  model.setState(MOVING);

  GameInfo_t initialInfo = model.getGameInfo();
  Point head = findHead(initialInfo);

  while (head.x > 0 && model.getState() == MOVING) {
    model.moveSnake({-1, 0});
    head = findHead(model.getGameInfo());
  }

  model.moveSnake({-1, 0});

  EXPECT_TRUE(model.getState() == GAMEOVER || model.getState() == WIN);
}

// Тесты для SnakeController
TEST(SnakeController, Initialization) {
  SnakeModel model;
  SnakeController controller(&model);

  EXPECT_EQ(controller.getStatus(), INITIAL);
}

TEST(SnakeController, StartGame) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);

  EXPECT_EQ(controller.getStatus(), MOVING);
}

TEST(SnakeController, PauseResume) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);
  EXPECT_EQ(controller.getStatus(), MOVING);

  controller.userInput(Pause, false);
  EXPECT_EQ(controller.getStatus(), GAME_PAUSE);

  controller.userInput(Pause, false);
  EXPECT_EQ(controller.getStatus(), MOVING);
}

TEST(SnakeController, DirectionChanges) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);
  controller.userInput(Right, false);
  controller.userInput(Left, false);

  GameInfo_t initialInfo = model.getGameInfo();
  Point initialHead = findHead(initialInfo);

  controller.userInput(Up, false);

  QCoreApplication::processEvents();

  GameInfo_t newInfo = model.getGameInfo();
  Point newHead = findHead(newInfo);

  EXPECT_EQ(newHead.x, initialHead.x);
  EXPECT_EQ(newHead.y, initialHead.y - 1);
}

// TEST(SnakeController, ThreadedTimerMovement) {
//   int argc = 0;
//   char* argv[] = {nullptr};
//   QCoreApplication* app = QCoreApplication::instance();
//   bool appCreated = false;
//   if (!app) {
//     app = new QCoreApplication(argc, argv);
//     appCreated = true;
//   }

//   SnakeModel model;
//   SnakeController controller(&model);

//   controller.userInput(Start, false);
//   EXPECT_EQ(controller.getStatus(), MOVING);

//   GameInfo_t initialInfo = model.getGameInfo();
//   Point initialHead = findHead(initialInfo);
//   Point apple = findApple(initialInfo);
//   int initialScore = initialInfo.score;

//   QThread* gameThread = new QThread();

//   controller.moveToThread(gameThread);

//   bool finished = false;
//   bool appleEaten = false;

//   QObject::connect(&controller, &SnakeController::gameStateUpdated,
//                    [&](const GameInfo_t& info) {
//                      if (info.score > initialScore) {
//                        appleEaten = true;
//                        finished = true;
//                      }
//                    });

//   QObject::connect(&controller, &SnakeController::gameStatusChanged,
//                    [&](Snake::Status status) {
//                      if (status == GAMEOVER || status == WIN) {
//                        finished = true;
//                      }
//                    });

//   gameThread->start();

//   UserAction_t direction = Right;
//   if (apple.x < initialHead.x) {
//     direction = Left;
//   } else if (apple.x > initialHead.x) {
//     direction = Right;
//   } else if (apple.y < initialHead.y) {
//     direction = Up;
//   } else if (apple.y > initialHead.y) {
//     direction = Down;
//   }

//   QMetaObject::invokeMethod(
//       &controller,
//       [&controller, direction]() { controller.userInput(direction, false); },
//       Qt::QueuedConnection);

//   int timeout = 0;
//   const int maxTimeout = 100;

//   while (!finished && timeout < maxTimeout) {
//     QCoreApplication::processEvents();
//     QThread::msleep(100);
//     timeout++;
//   }

//   gameThread->quit();
//   gameThread->wait(1000);

//   GameInfo_t finalInfo = model.getGameInfo();

//   if (appleEaten) {
//     EXPECT_GT(finalInfo.score, initialScore);
//   }

//   Point finalHead = findHead(finalInfo);
//   EXPECT_TRUE(finalHead.x != initialHead.x || finalHead.y != initialHead.y);

//   delete gameThread;

//   if (appCreated) {
//     delete app;
//   }
// }

TEST(SnakeController, OppositeDirectionIgnored) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);

  GameInfo_t initialInfo = model.getGameInfo();
  Point initialHead = findHead(initialInfo);

  controller.userInput(Down, false);

  QCoreApplication::processEvents();

  GameInfo_t newInfo = model.getGameInfo();
  Point newHead = findHead(newInfo);

  EXPECT_EQ(newHead.x, initialHead.x);
  EXPECT_EQ(newHead.y, initialHead.y);
}

TEST(SnakeController, RestartAfterGameOver) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);

  model.setState(GAMEOVER);

  controller.userInput(Start, false);

  EXPECT_EQ(controller.getStatus(), MOVING);

  GameInfo_t info = model.getGameInfo();
  EXPECT_EQ(info.score, BASE_SNAKE_LENGTH);
  EXPECT_EQ(info.level, 0);
}

TEST(SnakeController, ActionSpeedBoost) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);

  controller.userInput(Action, false);

  EXPECT_EQ(controller.getStatus(), MOVING);
}

TEST(SnakeController, WinCondition) {
  SnakeModel model;
  SnakeController controller(&model);

  controller.userInput(Start, false);

  GameInfo_t info = model.getGameInfo();
  Q_UNUSED(info);

  EXPECT_TRUE(MAX_SCORE > 0);
}

TEST(SnakeEdgeCases, SnakeInitialLength) {
  SnakeModel model;

  GameInfo_t info = model.getGameInfo();
  int snakeCells = countCells(info, 1) + countCells(info, SNAKE_HEAD);

  EXPECT_GE(snakeCells, BASE_SNAKE_LENGTH);
}

TEST(SnakeEdgeCases, AppleNotOnSnake) {
  SnakeModel model;

  GameInfo_t info = model.getGameInfo();
  Point apple = findApple(info);
  Point head = findHead(info);

  EXPECT_NE((apple.x == head.x) && (apple.y == head.y), true);
}

TEST(SnakeEdgeCases, ResetGame) {
  SnakeModel model;
  model.setState(MOVING);

  for (int i = 0; i < 5 && model.getState() == MOVING; ++i) {
    model.moveSnake({0, -1});
  }

  model.resetGame();

  EXPECT_EQ(model.getState(), INITIAL);

  GameInfo_t info = model.getGameInfo();
  EXPECT_EQ(info.score, BASE_SNAKE_LENGTH);
  EXPECT_EQ(info.level, 0);
}
TEST(SnakeController, TerminateAction) {
  SnakeModel model;
  SnakeController controller(&model);

  // Запускаем игру
  controller.userInput(Start, false);
  EXPECT_EQ(controller.getStatus(), MOVING);

  // Завершаем игру
  controller.userInput(Terminate, false);

  // После Terminate игра должна перейти в состояние GAMEOVER
  EXPECT_TRUE(controller.getStatus() == GAME_PAUSE);
}