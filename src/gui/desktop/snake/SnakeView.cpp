#include "SnakeView.hpp"

#include <qmath.h>

#include <QPainter>
#include <QPainterPath>

#include "../helpers/GameGraphicsHelper.hpp"

using namespace s21;
using namespace Snake;

SnakeView::SnakeView(SnakeController* controller, QWidget* parent)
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
  connect(animationTimer_, &QTimer::timeout, this, &SnakeView::updateAnimation);
  animationTimer_->start(16);
#endif

  connect(this, &SnakeView::userInput, controller_,
          &SnakeController::userInput);
  connect(controller_, &SnakeController::gameStateUpdated, this,
          &SnakeView::updateCurrentState);
}

#ifdef NEXT_GEN
SnakeView::~SnakeView() {
  animationTimer_->stop();
  delete animationTimer_;
}

void SnakeView::updateAnimation() {
  GameGraphicsHelper::updateCommonAnimation(animationTime_, stars_, particles_,
                                            particleVelocities_, size());
  update();
}
#endif

void SnakeView::paintEvent(QPaintEvent* e) {
  Q_UNUSED(e);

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
#ifdef NEXT_GEN
  drawGlowEffects(painter);
#endif

  drawObjects(painter);
}

void SnakeView::keyPressEvent(QKeyEvent* e) {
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

GameInfo_t SnakeView::getCurrentState() const {
  return controller_->getCurrentState();
}

QString SnakeView::getCurrentStatus() const {
  int status = controller_->getStatus();
  QString result;

  switch (status) {
    case MOVING:
      result = "MOVING";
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

void SnakeView::drawObjects(QPainter& painter) {
  GameInfo_t gameInfo = getCurrentState();

  // Вычисляем параметры игрового поля как в drawGrid
  int gameFieldWidth = width() / 2;
  int cellSize = gameFieldWidth / FIELD_WIDTH;
  int gameFieldHeight = cellSize * FIELD_HEIGHT;
  int offsetY = (height() - gameFieldHeight) / 2;  // Центрирование по вертикали

  painter.setPen(Qt::NoPen);

  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      if (gameInfo.field[i][j] == 0) continue;

      // Вычисляем координаты клетки с учетом центрирования
      int x = j * cellSize;
      int y = offsetY + i * cellSize;
      // QRect - прямоугольник
      QRect cellRect(x, y, cellSize, cellSize);

      // Определяем что рисовать
      if (gameInfo.field[i][j] == 1) {  // Тело змеи
        drawSnakeBody(painter, cellRect);
      } else if (gameInfo.field[i][j] == SNAKE_HEAD) {
        drawSnakeHead(painter, cellRect);
      } else if (gameInfo.field[i][j] == APPLE) {
        drawApple(painter, cellRect);
      }
    }
  }
}

void SnakeView::drawSnakeBody(QPainter& painter, const QRect& cellRect) {
  QRadialGradient gradient(cellRect.center(), cellRect.width() / 2.0);
  gradient.setColorAt(0, QColor(0, 255, 0, 200));  // Ярко-зеленый в центре
  gradient.setColorAt(1, QColor(0, 180, 0, 150));  // Темно-зеленый по краям

  painter.setBrush(gradient);

  // Рисуем слегка уменьшенный эллипс для эффекта отступа
  int margin = cellRect.width() / 10;  // 10% отступа
  painter.drawEllipse(cellRect.adjusted(margin, margin, -margin, -margin));
}

void SnakeView::drawSnakeHead(QPainter& painter, const QRect& cellRect) {
  // Пульсирующая анимация для головы
  float scale = 1.0f + 0.05f * sin(animationTime_ * 3);
  int sizeChange = cellRect.width() * (scale - 1) / 2;
  // растягиваем голову змеи
  QRect animatedRect =
      cellRect.adjusted(-sizeChange, -sizeChange, sizeChange, sizeChange);

  QRadialGradient gradient(animatedRect.center(), animatedRect.width() / 2.0);
  gradient.setColorAt(0, QColor(255, 255, 255, 220));  // Белый в центре
  gradient.setColorAt(0.5, QColor(200, 255, 200, 200));  // Светло-зеленый
  gradient.setColorAt(1, QColor(150, 255, 150, 180));  // Зеленый по краям

  painter.setBrush(gradient);

  int margin = animatedRect.width() / 8;
  painter.drawEllipse(animatedRect.adjusted(margin, margin, -margin, -margin));

#ifdef NEXT_GEN
  drawSnakeEyes(painter, animatedRect);
#endif
}

void SnakeView::drawApple(QPainter& painter, const QRect& cellRect) {
  // Пульсирующая анимация для яблока
  float scale = 1.0f + 0.1f * sin(animationTime_ * 4);
  int sizeChange = cellRect.width() * (scale - 1) / 2;
  QRect animatedRect =
      cellRect.adjusted(-sizeChange, -sizeChange, sizeChange, sizeChange);

  QRadialGradient gradient(animatedRect.center(), animatedRect.width() / 2.0);
  gradient.setColorAt(0, QColor(255, 50, 50, 220));  // Ярко-красный
  gradient.setColorAt(0.7, QColor(220, 30, 30, 200));  // Красный
  gradient.setColorAt(1, QColor(180, 0, 0, 180));  // Темно-красный

  painter.setBrush(gradient);

  int margin = animatedRect.width() / 6;
  painter.drawEllipse(animatedRect.adjusted(margin, margin, -margin, -margin));

#ifdef NEXT_GEN
  drawAppleLeaf(painter, animatedRect);
#endif
}

#ifdef NEXT_GEN
void SnakeView::drawSnakeEyes(QPainter& painter, const QRect& headRect) {
  // Рисуем глаза змеи
  int eyeSize = headRect.width() / 5;
  int eyeOffset = headRect.width() / 4;

  // Левый глаз
  QPoint leftEye = headRect.center() + QPoint(-eyeOffset, -eyeOffset / 2);
  painter.setBrush(Qt::black);
  painter.drawEllipse(leftEye, eyeSize / 2, eyeSize / 2);

  // Правый глаз
  QPoint rightEye = headRect.center() + QPoint(eyeOffset, -eyeOffset / 2);
  painter.drawEllipse(rightEye, eyeSize / 2, eyeSize / 2);
}

void SnakeView::drawAppleLeaf(QPainter& painter, const QRect& appleRect) {
  // Рисуем листик на яблоке
  QPoint leafCenter = appleRect.topLeft() +
                      QPoint(appleRect.width() * 0.7, appleRect.height() * 0.3);
  int leafSize = appleRect.width() / 4;

  QPainterPath leafPath;
  leafPath.moveTo(leafCenter);
  leafPath.quadTo(leafCenter + QPoint(-leafSize, -leafSize),
                  leafCenter + QPoint(0, -leafSize * 2));
  leafPath.quadTo(leafCenter + QPoint(leafSize, -leafSize), leafCenter);

  painter.setBrush(QColor(100, 200, 100, 200));
  painter.setPen(QPen(QColor(80, 180, 80), 1));
  painter.drawPath(leafPath);
}
#endif

#ifdef NEXT_GEN
void SnakeView::drawGlowEffects(QPainter& painter) {
  GameInfo_t gameInfo = getCurrentState();

  // Свечение вокруг змеи и яблок
  painter.setPen(Qt::NoPen);

  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      QPoint center(j * DOT_WIDTH + DOT_WIDTH / 2,
                    i * DOT_WIDTH + DOT_WIDTH / 2);

      if (gameInfo.field[i][j] == 1 || gameInfo.field[i][j] == SNAKE_HEAD) {
        // Свечение змеи
        QRadialGradient snakeGlow(center, 30);
        snakeGlow.setColorAt(0, QColor(0, 255, 0, 40));
        snakeGlow.setColorAt(1, QColor(0, 255, 0, 0));
        painter.setBrush(snakeGlow);
        painter.drawEllipse(center, 30, 30);

      } else if (gameInfo.field[i][j] == APPLE) {
        // Свечение яблока
        QRadialGradient appleGlow(center, 40);
        appleGlow.setColorAt(0, QColor(255, 0, 0, 30));
        appleGlow.setColorAt(1, QColor(255, 0, 0, 0));
        painter.setBrush(appleGlow);
        painter.drawEllipse(center, 40, 40);
      }
    }
  }
}
#endif