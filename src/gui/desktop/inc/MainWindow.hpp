#pragma once

#include <QMainWindow>
#include <QStackedWidget>

#include "../snake/SnakeView.hpp"
#include "../tetris/TetrisWidget.hpp"
#include "MainMenu.hpp"

namespace s21 {

class MainWindow : public QMainWindow {
  Q_OBJECT

  static constexpr int WINDOW_WIDTH = 1000;
  static constexpr int WINDOW_HEIGHT = 1000;

 public:
  explicit MainWindow(QWidget* parent = nullptr);
  ~MainWindow() override;

 protected:
  void keyPressEvent(QKeyEvent* event) override;

 private slots:
  void showTetris();
  void showSnake();
  void showMainMenu();

 private:
  TetrisWidget* m_tetrisWidget;
  SnakeView* m_snakeWidget;
  MainMenu* m_mainMenu;
  QStackedWidget* m_stackedWidget;

  // ? Controllers
  SnakeController* m_snakeController;
  TetrisController* m_tetrisController;

  // ? Models
  SnakeModel* m_snakeModel;
  TetrisModel* m_tetrisModel;
};

}  // namespace s21