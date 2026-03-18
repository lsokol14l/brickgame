#include "TetrisWidget.hpp"

#include <QEvent>
#include <QKeyEvent>
#include <QPainter>

#include "../helpers/GameGraphicsHelper.hpp"
#include "qnamespace.h"

using namespace s21;
using namespace Tetris;

TetrisWidget::TetrisWidget(TetrisController* controller, QWidget* parent)
    : QWidget(parent), controller_(controller) {
  setWindowTitle("Snake");
  resize(500, 1000);

  animationTime_ = 0.0;
#ifdef NEXT_GEN
  // Инициализация звезд и частиц
  GameGraphicsHelper::initializeStars(stars_, size());
  GameGraphicsHelper::initializeParticles(particles_, particleVelocities_,
                                          particleColors_, size());

  // Таймер анимации (60 FPS)
  animationTimer_ = new QTimer(this);
  connect(animationTimer_, &QTimer::timeout, this,
          &TetrisWidget::updateAnimation);
  animationTimer_->start(16);
#endif

  connect(this, &TetrisWidget::userInput, controller_,
          &TetrisController::userInput);
  connect(controller_, &TetrisController::gameStateUpdated, this,
          &TetrisWidget::updateCurrentState);
}

#ifdef NEXT_GEN
TetrisWidget::~TetrisWidget() {
  animationTimer_->stop();
  delete animationTimer_;
}

void TetrisWidget::updateAnimation() {
  GameGraphicsHelper::updateCommonAnimation(animationTime_, stars_, particles_,
                                            particleVelocities_, size());
  update();
}
#endif

void TetrisWidget::paintEvent(QPaintEvent* event) {
  Q_UNUSED(event);

  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);

#ifdef NEXT_GEN
  // Используем Helper для общих элементов
  GameGraphicsHelper::drawSlitherBackground(painter, size());
  GameGraphicsHelper::drawStars(painter, stars_, animationTime_);
  GameGraphicsHelper::drawParticles(painter, particles_, particleColors_,
                                    animationTime_);
#endif

  GameGraphicsHelper::drawGrid(painter, size());

  // Информационная панель через Helper
  QStringList gameStats = {
      "Score: " + QString::number(getCurrentState().score),
      "High Score: " + QString::number(getCurrentState().high_score),
      "Level: " + QString::number(getCurrentState().level),
      "Speed: " + QString::number(getCurrentState().speed)};

  QStringList controls = {"S - Start Game", "P - Pause/Resume",
                          "ESC - Main Menu", "SPACE - Action",
                          "↑↓←→ - Move Snake"};

  GameGraphicsHelper::drawInfoPanel(painter, size(), "SNAKE",
                                    getCurrentStatus(), gameStats, controls);

  drawObjects(painter);
}

void TetrisWidget::keyPressEvent(QKeyEvent* e) {
  int key = e->key();

  switch (key) {
    case Qt::Key_S: {
      emit userInput(Start, false);
      break;
    }
    case Qt::Key_P: {
      emit userInput(Pause, false);
      break;
    }
    case Qt::Key_Escape: {
      emit userInput(Terminate, false);
      emit showMainMenu();
      break;
    }
    case Qt::Key_Left: {
      emit userInput(Left, false);
      break;
    }
    case Qt::Key_Right: {
      emit userInput(Right, false);
      break;
    }
    case Qt::Key_Up: {
      emit userInput(Up, false);
      break;
    }
    case Qt::Key_Down: {
      emit userInput(Down, false);
      break;
    }
    case Qt::Key_Space: {
      emit userInput(Action, false);
      break;
    }
  }
}

GameInfo_t TetrisWidget::getCurrentState() const {
  return controller_->getCurrentState();
}

QString TetrisWidget::getCurrentStatus() const {
  int status = controller_->getStatus();
  QString result;

  switch (status) {
    case INITIAL:
      result = "INITIAL";
      break;
    case MOVING:
      result = "MOVING";
      break;
    case ATTACHING:
      result = "ATTACHING";
      break;
    case GAMEOVER: {
      result = "GAME OVER";
      break;
    }
    case GAME_PAUSE: {
      result = "GAME PAUSED";
      break;
    }
    case WIN: {
      result = "YOU WIN!";
      break;
    }
  }

  return result;
}

void TetrisWidget::drawObjects(QPainter& painter) {
  GameInfo_t gameInfo = getCurrentState();
  drawNextBlock(painter);

  // Вычисляем параметры игрового поля
  int gameFieldWidth = width() / 2;
  int cellSize = gameFieldWidth / FIELD_WIDTH;

  painter.setPen(Qt::NoPen);

  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      int cellValue = gameInfo.field[i][j];
      if (cellValue == 0) continue;

      // Вычисляем координаты
      int x = j * cellSize;
      int y = i * cellSize;
      QRect cellRect(x, y, cellSize, cellSize);

      // Устанавливаем цвет блока
      setBlockColor(painter, static_cast<BlockType>(cellValue - 1));

      drawBlock(painter, cellRect);
    }
  }
}

void TetrisWidget::drawNextBlock(QPainter& painter) {
  GameInfo_t gameInfo = getCurrentState();
  int** nextBlock = gameInfo.next;

  if (!nextBlock) return;

  const QSize widgetSize = size();

  int panelX = widgetSize.width() / 2;
  int panelWidth = widgetSize.width() / 2;

  int nextFieldSize = 120;
  int cellSize = nextFieldSize / 4;

  int offsetX = panelX + (panelWidth - nextFieldSize) / 2;

  int offsetY = 250;

  painter.setPen(QPen(QColor(80, 80, 120), 2));
  painter.setBrush(QBrush(QColor(40, 40, 70, 200)));
  painter.drawRect(offsetX, offsetY, nextFieldSize, nextFieldSize);

  // Сетка 4x4
  painter.setPen(QPen(QColor(100, 100, 140), 1));
  for (int i = 1; i < 4; ++i) {
    painter.drawLine(offsetX + i * cellSize, offsetY, offsetX + i * cellSize,
                     offsetY + nextFieldSize);
    painter.drawLine(offsetX, offsetY + i * cellSize, offsetX + nextFieldSize,
                     offsetY + i * cellSize);
  }

  painter.setPen(Qt::NoPen);

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (nextBlock[i][j] != 0) {
        int x = offsetX + j * cellSize;
        int y = offsetY + i * cellSize;
        QRect cellRect(x, y, cellSize, cellSize);

        setBlockColor(painter, static_cast<BlockType>(nextBlock[i][j] - 1));

        drawMiniBlock(painter, cellRect);
      }
    }
  }

  painter.setPen(QColor(255, 255, 255));
  QFont font = painter.font();
  font.setBold(true);
  font.setPointSize(12);
  painter.setFont(font);
  painter.drawText(offsetX, offsetY - 10, "NEXT:");
}

void TetrisWidget::drawMiniBlock(QPainter& painter, const QRect& cellRect) {
  QColor baseColor = painter.brush().color();

  painter.setBrush(baseColor);
  painter.drawRect(cellRect);

  painter.setPen(QPen(baseColor.lighter(150), 1));
  painter.drawLine(cellRect.topLeft(), cellRect.topRight());
  painter.drawLine(cellRect.topLeft(), cellRect.bottomLeft());

  painter.setPen(QPen(baseColor.darker(150), 1));
  painter.drawLine(cellRect.bottomLeft(), cellRect.bottomRight());
  painter.drawLine(cellRect.topRight(), cellRect.bottomRight());

  painter.setPen(Qt::NoPen);
}

void TetrisWidget::setBlockColor(QPainter& painter, BlockType blockType) {
  switch (blockType) {
    case FIRST_BLOCK:
      painter.setBrush(QBrush(Qt::red));
      break;
    case SECOND_BLOCK:
      painter.setBrush(QBrush(QColor(210, 114, 6)));
      break;
    case THIRD_BLOCK:
      painter.setBrush(QBrush(Qt::yellow));
      break;
    case FOURTH_BLOCK:
      painter.setBrush(QBrush(QColor(243, 9, 226)));
      break;
    case FIFTH_BLOCK:
      painter.setBrush(QBrush(Qt::green));
      break;
    case SIXTH_BLOCK:
      painter.setBrush(QBrush(Qt::blue));
      break;
    case SEVENTH_BLOCK:
      painter.setBrush(QBrush(Qt::magenta));
      break;
  }
}

void TetrisWidget::drawBlock(QPainter& painter, const QRect& cellRect) {
  // Рисуем основной прямоугольник
  painter.drawRect(cellRect);

  QLinearGradient gradient(cellRect.topLeft(), cellRect.bottomRight());
  gradient.setColorAt(0, painter.brush().color().lighter(150));  // светлее
  gradient.setColorAt(1, painter.brush().color().darker(150));  // темнее

  painter.setBrush(gradient);
  painter.drawRect(cellRect);

  // Рамка вокруг блока
  painter.setPen(QPen(Qt::black, 1));
  painter.setBrush(Qt::NoBrush);
  painter.drawRect(cellRect);
}