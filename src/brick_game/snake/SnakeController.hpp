#pragma once
#include <QKeyEvent>
#include <QObject>
#include <QTimer>

#include "SnakeModel.hpp"

namespace s21 {

class SnakeController : public QObject {
  Q_OBJECT
 public:
  // ? CTORS
  explicit SnakeController(SnakeModel *model, QObject *parent = nullptr);
  ~SnakeController();

 signals:
  void gameStateUpdated(const GameInfo_t &gameInfo);
  void gameStatusChanged(Snake::Status status);
  void gameOver();
  void scoreUpdated(int score);

  // ? Обработчики событий
 public slots:
  void userInput(UserAction_t action, bool hold);  // *

 public:
  void processPause();          // *
  void processStart();          // *
  void processRestart();        // *
  void processMove(Point dir);  // *
  void processAction();         // *

  // ? Геттеры
  GameInfo_t getCurrentState() { return model_->getGameInfo(); }  // *
  Point getDirection(Snake::Direction DIR);                       // *
  int getStatus();

  // ? Вспомогательные функции
  bool isExit() const { return model_->getState() == Snake::EXIT; }      // *
  bool isOver() const { return model_->getState() == Snake::GAMEOVER; }  // *

  // ? слоты
 private slots:
  void onTimeout();  // *

  // ? таймер
  void startWaitingForInput();  // *

 private:
  SnakeModel *model_;

  QTimer *inputTimer_;
  bool waitingForInput_;

  Point direction_ = getDirection(Snake::DIR_UP);
};
}  // namespace s21