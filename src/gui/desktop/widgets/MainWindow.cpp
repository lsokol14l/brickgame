#include "../inc/MainWindow.hpp"

#include <QDebug>
#include <QKeyEvent>

using namespace s21;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      m_tetrisWidget(nullptr),
      m_snakeWidget(nullptr),
      m_mainMenu(new MainMenu(this)),
      m_stackedWidget(new QStackedWidget(this)) {
  setWindowTitle("Brick Game");
  resize(MainWindow::WINDOW_WIDTH, MainWindow::WINDOW_HEIGHT);

  // используем stackedWidget, чтобы просто переключать слои
  m_stackedWidget->addWidget(m_mainMenu);
  setCentralWidget(m_stackedWidget);

  connect(m_mainMenu, &MainMenu::tetrisSelected, this, &MainWindow::showTetris);
  connect(m_mainMenu, &MainMenu::snakeSelected, this, &MainWindow::showSnake);
}

MainWindow::~MainWindow() {
  if (m_snakeWidget) {
    m_stackedWidget->removeWidget(m_snakeWidget);
    delete m_snakeWidget;
  }

  if (m_tetrisWidget) {
    m_stackedWidget->removeWidget(m_tetrisWidget);
    delete m_tetrisWidget;
  }

  // Контроллер и модель не имеют родителя, удаляем вручную
  if (m_snakeWidget) {
    delete m_snakeController;
    delete m_snakeModel;
  }
  if (m_tetrisWidget) {
    delete m_tetrisController;
    delete m_tetrisModel;
  }
}

void MainWindow::showTetris() {
  if (!m_tetrisWidget) {
    m_tetrisModel = new TetrisModel();
    m_tetrisController = new TetrisController(m_tetrisModel);
    m_tetrisWidget = new TetrisWidget(m_tetrisController, this);
    m_stackedWidget->addWidget(m_tetrisWidget);

    connect(m_tetrisWidget, &TetrisWidget::showMainMenu, this,
            &MainWindow::showMainMenu);
  }

  m_stackedWidget->setCurrentWidget(m_tetrisWidget);
  setWindowTitle("Brick Game - Тетрис");
}

void MainWindow::showSnake() {
  if (!m_snakeWidget) {
    m_snakeModel = new SnakeModel();
    m_snakeController = new SnakeController(m_snakeModel);
    m_snakeWidget = new SnakeView(m_snakeController, this);
    m_stackedWidget->addWidget(m_snakeWidget);

    connect(m_snakeWidget, &SnakeView::showMainMenu, this,
            &MainWindow::showMainMenu);
  }

  m_stackedWidget->setCurrentWidget(m_snakeWidget);
  setWindowTitle("Brick Game - Змейка");
}

void MainWindow::showMainMenu() {
  setWindowTitle("Brick Game");
  m_stackedWidget->setCurrentWidget(m_mainMenu);
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  if (event->key() == Qt::Key_Escape) {
    showMainMenu();
    event->accept();
  } else {
    // прокидываем собития на другие виджеты
    QMainWindow::keyPressEvent(event);
  }
}