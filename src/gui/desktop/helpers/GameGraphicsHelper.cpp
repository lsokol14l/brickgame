#include "GameGraphicsHelper.hpp"

#include <QFont>
#include <random>

#include "../../../../inc/defines_snake.hpp"

std::random_device rd_;
std::mt19937 gen_(rd_());
std::uniform_real_distribution<> dis_(0.0, 1.0);

void GameGraphicsHelper::drawInfoPanel(QPainter& painter,
                                       const QSize& widgetSize,
                                       const QString& gameTitle,
                                       const QString& status,
                                       const QStringList& gameStats,
                                       const QStringList& controls) {
  // Правая половина окна
  int panelWidth = widgetSize.width() / 2;
  int panelHeight = widgetSize.height();

  // Фон панели информации
  QRect panelRect(panelWidth, 0, panelWidth, panelHeight);
  painter.fillRect(panelRect, createPanelGradient(panelRect));

  // Разделительная линия
  painter.setPen(QPen(QColor(100, 100, 150, 200), 3));
  painter.drawLine(panelWidth, 0, panelWidth, panelHeight);

  // Настройки текста
  int textX = panelWidth + 20;
  int textY = 40;
  int titleSpacing = 40;
  int lineSpacing = 25;
  int sectionSpacing = 15;

  // Заголовок игры
  painter.setFont(getTitleFont());
  painter.setPen(QColor(255, 255, 255));
  painter.drawText(textX, textY, gameTitle);
  textY += titleSpacing;

  // Статус игры
  painter.setFont(getInfoFont());
  QString statusText = "STATUS: " + status;
  painter.setPen(QColor(50, 205, 50));
  painter.drawText(textX, textY, statusText);
  painter.setPen(QColor(255, 255, 255));
  textY += lineSpacing + sectionSpacing;

  // Статистика игры
  painter.setFont(getInfoFont());
  for (const QString& stat : gameStats) {
    painter.drawText(textX, textY, stat);
    textY += lineSpacing;
  }
  textY += sectionSpacing;

  // Управление
  painter.setPen(QColor(200, 200, 255));
  painter.drawText(textX, textY, "CONTROLS:");
  textY += lineSpacing;

  painter.setFont(getSmallFont());
  for (const QString& control : controls) {
    painter.drawText(textX + 10, textY, control);
    textY += lineSpacing - 5;
  }
}

void GameGraphicsHelper::drawGrid(QPainter& painter, const QSize& widgetSize) {
  // Тонкие полупрозрачные линии сетки
  painter.setPen(QPen(QColor(100, 100, 150, 50), 0.5));

  int gameFieldWidth = widgetSize.width() / 2;

  // Точная высота для 20 клеток без отступов
  int cellHeight = gameFieldWidth / FIELD_WIDTH;
  int gameFieldHeight = cellHeight * FIELD_HEIGHT;

  int startY = 0;

  // Вертикальные линии
  for (int x = 0; x <= gameFieldWidth; x += gameFieldWidth / FIELD_WIDTH) {
    painter.drawLine(x, startY, x, startY + gameFieldHeight);
  }

  // Горизонтальные линии
  for (int y = 0; y <= gameFieldHeight; y += cellHeight) {
    painter.drawLine(0, startY + y, gameFieldWidth, startY + y);
  }
}

void GameGraphicsHelper::drawSlitherBackground(QPainter& painter,
                                               const QSize& size) {
  QLinearGradient bgGradient(0, 0, size.width(), size.height());
  bgGradient.setColorAt(0, QColor(5, 5, 25));
  bgGradient.setColorAt(0.5, QColor(10, 10, 40));
  bgGradient.setColorAt(1, QColor(15, 15, 50));
  painter.fillRect(0, 0, size.width(), size.height(), bgGradient);
}

void GameGraphicsHelper::drawStars(QPainter& painter,
                                   const QVector<QPointF>& stars,
                                   float animationTime) {
  painter.setPen(Qt::NoPen);

  for (const auto& star : stars) {
    float size = 1.0f + 0.5f * sin(animationTime + star.x() * 0.1f);
    float alpha = 100 + 50 * sin(animationTime * 2 + star.y() * 0.05f);

    painter.setBrush(QColor(200, 200, 255, alpha));
    painter.drawEllipse(star, size, size);
  }
}

void GameGraphicsHelper::drawParticles(QPainter& painter,
                                       const QVector<QPointF>& particles,
                                       const QVector<QColor>& particleColors,
                                       float animationTime) {
  painter.setPen(Qt::NoPen);

  for (int i = 0; i < particles.size(); ++i) {
    const auto& particle = particles[i];
    const auto& color = particleColors[i];

    float size = 2.0f + 1.0f * sin(animationTime * 3 + i * 0.1f);
    painter.setBrush(color);
    painter.drawEllipse(particle, size, size);
  }
}

void GameGraphicsHelper::initializeStars(QVector<QPointF>& stars,
                                         const QSize& size, int count) {
  stars.clear();
  for (int i = 0; i < count; ++i) {
    stars.append(
        QPointF(dis_(gen_) * size.width(), dis_(gen_) * size.height()));
  }
}

void GameGraphicsHelper::initializeParticles(
    QVector<QPointF>& particles, QVector<QPointF>& particleVelocities,
    QVector<QColor>& particleColors, const QSize& size, int count) {
  particles.clear();
  particleVelocities.clear();
  particleColors.clear();

  for (int i = 0; i < count; ++i) {
    particles.append(
        QPointF(dis_(gen_) * size.width(), dis_(gen_) * size.height()));
    particleVelocities.append(
        QPointF((dis_(gen_) - 0.5) * 0.5, (dis_(gen_) - 0.5) * 0.5));
    particleColors.append(QColor::fromHsvF(dis_(gen_), 0.8, 0.9, 0.6));
  }
}

void GameGraphicsHelper::updateCommonAnimation(
    float& animationTime, QVector<QPointF>& stars, QVector<QPointF>& particles,
    QVector<QPointF>& particleVelocities, const QSize& size) {
  animationTime += 0.016f;

  // Обновляем движение звезд
  for (auto& star : stars) {
    star.setY(star.y() + 0.1f);
    if (star.y() > size.height()) star.setY(0);
  }

  // Обновляем движение частиц
  for (int i = 0; i < particles.size(); ++i) {
    particles[i] += particleVelocities[i];

    if (particles[i].x() < 0 || particles[i].x() > size.width() ||
        particles[i].y() < 0 || particles[i].y() > size.height()) {
      particles[i] =
          QPointF(dis_(gen_) * size.width(), dis_(gen_) * size.height());
      particleVelocities[i] =
          QPointF((dis_(gen_) - 0.5) * 0.5, (dis_(gen_) - 0.5) * 0.5);
    }
  }
}

QLinearGradient GameGraphicsHelper::createPanelGradient(const QRect& rect) {
  QLinearGradient gradient(rect.topLeft(), rect.topRight());
  gradient.setColorAt(0, QColor(0, 0, 0, 180));
  gradient.setColorAt(1, QColor(30, 30, 60, 180));
  return gradient;
}

QFont GameGraphicsHelper::getTitleFont() {
  return QFont("Arial", 16, QFont::Bold);
}

QFont GameGraphicsHelper::getInfoFont() {
  return QFont("Arial", 12, QFont::Normal);
}

QFont GameGraphicsHelper::getSmallFont() {
  return QFont("Arial", 10, QFont::Normal);
}