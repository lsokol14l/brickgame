#pragma once

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace s21 {

class MainMenu : public QWidget {
  Q_OBJECT

 public:
  explicit MainMenu(QWidget* parent = nullptr);

 signals:
  void tetrisSelected();
  void snakeSelected();

 private slots:
  void onTetrisClicked();
  void onSnakeClicked();

 private:
  void setupUI();
  void setupConnections();

  QPushButton* m_TetrisButton;
  QPushButton* m_SnakeButton;
  QLabel* m_TitleLabel;
  QVBoxLayout* m_MainLayout;
};

}  // namespace s21