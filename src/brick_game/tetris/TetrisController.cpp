#include "TetrisController.hpp"

using namespace s21;
using namespace Tetris;

TetrisController::TetrisController(TetrisModel *model, QObject *parent)
    : QObject(parent), model_(model) {
  inputTimer_ = new QTimer(this);
  inputTimer_->setInterval(BASE_SPEED);
  inputTimer_->setSingleShot(true);

  connect(inputTimer_, &QTimer::timeout, this, &TetrisController::onTimeout);
}

TetrisController::~TetrisController() {
  inputTimer_->stop();
  delete inputTimer_;
}

void TetrisController::userInput(UserAction_t action, bool hold) {
  Q_UNUSED(hold);
  auto state_ = model_->getState();

  switch (action) {
    case Start: {
      if (state_ == INITIAL)
        processStart();
      else if (state_ == GAMEOVER || state_ == WIN)
        processRestart();
      break;
    }
    case Pause: {
      if (state_ == MOVING || state_ == GAME_PAUSE) processPause();
      break;
    }
    case Terminate: {
      if (state_ != GAME_PAUSE) processPause();
      break;
    }
    case Left: {
      if (state_ == MOVING) processMove(Left);
      break;
    }
    case Right: {
      if (state_ == MOVING) processMove(Right);
      break;
    }
    case Up: {
      break;
    }
    case Down: {
      if (state_ == MOVING) processMove(Down);
      break;
    }
    case Action: {
      if (state_ == MOVING) processAction();
      break;
    }
  }

  emit gameStateUpdated(model_->getGameInfo());
}

// ? обработчики

void TetrisController::processStart() {
  model_->setState(MOVING);
  startWaitingForInput();
  emit gameStatusChanged(MOVING);
}

void TetrisController::processRestart() {
  model_->resetGame();
  model_->setState(MOVING);
  startWaitingForInput();
  emit gameStatusChanged(MOVING);
}

void TetrisController::processPause() {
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

void TetrisController::processMove(UserAction_t action) {
  if (action == Left) {
    model_->moveBlock(Left);
  } else if (action == Right) {
    model_->moveBlock(Right);
  } else if (action == Down) {
    model_->moveBlock(Down);
  }
}

void TetrisController::processAction() { model_->rotateBlock(); }

// ? таймер
void TetrisController::onTimeout() {
  if (model_->getState() == MOVING) {
    // Таймер истек - пора падать вниз
    model_->moveBlockDownOneStep();

    // Снова ждем ввода
    startWaitingForInput();
    emit gameStateUpdated(model_->getGameInfo());
  }
}

void TetrisController::startWaitingForInput() {
  inputTimer_->stop();
  inputTimer_->start(BASE_SPEED - SPEED_STEP * getCurrentState().level);
}