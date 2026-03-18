#pragma once

#include <QLinearGradient>
#include <QPainter>
#include <QString>
#include <QStringList>

class GameGraphicsHelper {
 public:
  // Основная функция отрисовки информационной панели
  static void drawInfoPanel(QPainter& painter, const QSize& widgetSize,
                            const QString& gameTitle, const QString& status,
                            const QStringList& gameStats,
                            const QStringList& controls);
  static void drawGrid(QPainter& painter, const QSize& widgetSize);

  // Фоновые элементы (звезды, частицы)
  static void drawSlitherBackground(QPainter& painter, const QSize& size);
  static void drawStars(QPainter& painter, const QVector<QPointF>& stars,
                        float animationTime);
  static void drawParticles(QPainter& painter,
                            const QVector<QPointF>& particles,
                            const QVector<QColor>& particleColors,
                            float animationTime);

  // Анимационные помощники
  static void initializeStars(QVector<QPointF>& stars, const QSize& size,
                              int count = 300);
  static void initializeParticles(QVector<QPointF>& particles,
                                  QVector<QPointF>& particleVelocities,
                                  QVector<QColor>& particleColors,
                                  const QSize& size, int count = 200);
  static void updateCommonAnimation(float& animationTime,
                                    QVector<QPointF>& stars,
                                    QVector<QPointF>& particles,
                                    QVector<QPointF>& particleVelocities,
                                    const QSize& size);

  // Вспомогательные функции для стилизации
  static QLinearGradient createPanelGradient(const QRect& rect);
  static QFont getTitleFont();
  static QFont getInfoFont();
  static QFont getSmallFont();

 private:
  GameGraphicsHelper() = delete;
};