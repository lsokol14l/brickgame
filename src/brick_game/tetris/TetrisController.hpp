#pragma once

#include <QTimer>
#include <QWidget>

#include "../../../inc/defines_tetris.hpp"
#include "TetrisModel.hpp"

namespace s21 {
class TetrisController : public QObject {
  Q_OBJECT
 public:
  // ? CTOR
  explicit TetrisController(TetrisModel *model, QObject *parent = nullptr);
  ~TetrisController();

  // ? обработчики
  void processStart();
  void processRestart();
  void processPause();
  void processMove(UserAction_t action);
  void processAction();

 signals:
  void gameStateUpdated(const GameInfo_t &gameInfo);
  void gameStatusChanged(Tetris::Status status);
  void gameOver();
  void scoreUpdated(int score);

  // ? Обработчики событий
 public slots:
  void userInput(UserAction_t action, bool hold);  // *

  // ? геттеры
  GameInfo_t getCurrentState() { return model_->getGameInfo(); }  // *
  int getStatus() const { return model_->getState(); }

  // ? слоты
 private slots:
  void onTimeout();  // *

  // ? таймер
  void startWaitingForInput();  // *

 private:
  TetrisModel *model_;

  QTimer *inputTimer_;
};

}  // namespace s21