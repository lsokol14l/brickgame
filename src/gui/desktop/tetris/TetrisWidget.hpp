#pragma once
#include <QTimer>
#include <QWidget>

#include "../../../../inc/fsm.hpp"
#include "../../../brick_game/tetris/TetrisController.hpp"

namespace s21 {
#define NEXT_GEN

class TetrisWidget : public QWidget {
  Q_OBJECT

 public:
  explicit TetrisWidget(TetrisController* controller,
                        QWidget* parent = nullptr);
#ifdef NEXT_GEN
  virtual ~TetrisWidget();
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
  void updateCurrentState() { this->update(); }

  void drawObjects(QPainter& painter);
  void drawNextBlock(QPainter& painter);
  void setBlockColor(QPainter& painter, Tetris::BlockType blockType);
  void drawBlock(QPainter& painter, const QRect& cellRect);
  void drawMiniBlock(QPainter& painter, const QRect& cellRect);

 private:
  TetrisController* controller_;

  float animationTime_;
#ifdef NEXT_GEN
  // void drawGlowEffects(QPainter& painter);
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