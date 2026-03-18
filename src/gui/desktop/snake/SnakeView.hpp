#pragma once
#include <QLabel>
#include <QLayout>
#include <QWidget>

#include "../../../brick_game/snake/SnakeController.hpp"
#include "qpaintdevice.h"

namespace s21 {
#define NEXT_GEN

class SnakeView : public QWidget {
  Q_OBJECT
 public:
  explicit SnakeView(SnakeController* controller, QWidget* parent = nullptr);
#ifdef NEXT_GEN
  virtual ~SnakeView();
#endif

  GameInfo_t getCurrentState() const;
  QString getCurrentStatus() const;

 protected:
  void paintEvent(QPaintEvent* event) override;
  void keyPressEvent(QKeyEvent* e) override;

 private slots:
#ifdef NEXT_GEN
  void updateAnimation();
#endif

 signals:
  void userInput(UserAction_t action, bool hold);
  void showMainMenu();

 public slots:
  void closeWindow() { this->close(); }
  void updateCurrentState() { this->update(); }

 private:
  SnakeController* controller_;

  float animationTime_;

  // отрисовка игровых элементов
  void drawObjects(QPainter& painter);
  void drawSnakeBody(QPainter& painter, const QRect& cellRect);
  void drawSnakeHead(QPainter& painter, const QRect& cellRect);
  void drawApple(QPainter& painter, const QRect& cellRect);

#ifdef NEXT_GEN
  void drawGlowEffects(QPainter& painter);
  void drawSnakeEyes(QPainter& painter, const QRect& cellRect);
  void drawAppleLeaf(QPainter& painter, const QRect& cellRect);

  QTimer* animationTimer_;

  // Анимационные переменные
  QVector<QPointF> stars_;
  QVector<QPointF> particles_;
  QVector<QPointF> particleVelocities_;
  QVector<QColor> particleColors_;
#endif
};

}  // namespace s21