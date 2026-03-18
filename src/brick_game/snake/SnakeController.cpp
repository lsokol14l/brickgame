#include "SnakeController.hpp"

#include <QCoreApplication>

#include "SnakeModel.hpp"
#include "qglobal.h"

using namespace s21;
using namespace Snake;

SnakeController::SnakeController(SnakeModel* model, QObject* parent)
    : QObject(parent), model_(model) {
  inputTimer_ = new QTimer(this);
  inputTimer_->setInterval(BASE_SPEED);
  inputTimer_->setSingleShot(true);

  connect(inputTimer_, &QTimer::timeout, this, &SnakeController::onTimeout);
}

SnakeController::~SnakeController() {
  inputTimer_->stop();
  delete inputTimer_;
}

void SnakeController::userInput(UserAction_t action, bool hold) {
  Q_UNUSED(hold);
  auto state_ = model_->getState();

  switch (action) {
    // *
    case Start: {
      if (state_ == INITIAL)
        processStart();
      else if (state_ == GAMEOVER || state_ == WIN)
        processRestart();
      break;
    }
      // *
    case Pause: {
      if (state_ == MOVING || state_ == GAME_PAUSE) processPause();
      break;
    }
      // *
    case Terminate: {
      if (state_ != GAME_PAUSE) processPause();
      break;
    }
      // *
    case Left: {
      if (state_ == MOVING) processMove(getDirection(DIR_LEFT));
      break;
    }
      // *
    case Right: {
      if (state_ == MOVING) processMove(getDirection(DIR_RIGHT));
      break;
    }
      // *
    case Up: {
      if (state_ == MOVING) processMove(getDirection(DIR_UP));
      break;
    }
      // *
    case Down: {
      if (state_ == MOVING) processMove(getDirection(DIR_DOWN));
      break;
    }
    case Action: {
      if (state_ == MOVING) processAction();
      break;
    }
  }

  emit gameStateUpdated(model_->getGameInfo());
}

Point SnakeController::getDirection(Direction DIR) {
  Point direction;
  switch (DIR) {
    case DIR_DOWN:
      direction = {0, 1};
      break;
    case DIR_UP:
      direction = {0, -1};
      break;
    case DIR_RIGHT:
      direction = {1, 0};
      break;
    case DIR_LEFT:
      direction = {-1, 0};
      break;
  }

  return direction;
}

// ? обработчики событий
void SnakeController::processStart() {
  model_->setState(MOVING);
  startWaitingForInput();
  emit gameStatusChanged(MOVING);
}

void SnakeController::processRestart() {
  direction_ = getDirection(DIR_UP);

  model_->resetGame();
  model_->setState(MOVING);
  startWaitingForInput();
  emit gameStatusChanged(MOVING);
}

void SnakeController::processPause() {
  if (model_->getState() == MOVING) {
    inputTimer_->stop();
    model_->setState(GAME_PAUSE);
    emit gameStatusChanged(GAME_PAUSE);
  } else if (model_->getState() == GAME_PAUSE) {
    model_->setState(MOVING);
    startWaitingForInput();
    emit gameStatusChanged(MOVING);
  }
}

void SnakeController::processMove(Point dir) {
  if (dir.x != -direction_.x && dir.y != -direction_.y) {
    direction_ = dir;
    model_->moveSnake(direction_);

    // Перезапускаем таймер ожидания
    startWaitingForInput();
  }
}

void SnakeController::processAction() {
  if (model_->getState() == MOVING) {
    model_->moveSnake(direction_);
    inputTimer_->stop();
    // ускоряем змею в 2 раза при action
    inputTimer_->start(BASE_SPEED / 2);
    waitingForInput_ = true;
  }
}

// ? timer
void SnakeController::onTimeout() {
  // Таймер истек - пользователь не ввел направление
  if (model_->getState() == MOVING) {
    // Двигаем змейку в текущем направлении
    model_->moveSnake(direction_);

    // Снова ждем ввода
    startWaitingForInput();
    emit gameStateUpdated(model_->getGameInfo());
  }
}

void SnakeController::startWaitingForInput() {
  inputTimer_->stop();
  inputTimer_->start(BASE_SPEED - SPEED_STEP * getCurrentState().level);
  waitingForInput_ = true;
}

int SnakeController::getStatus() { return model_->getState(); }