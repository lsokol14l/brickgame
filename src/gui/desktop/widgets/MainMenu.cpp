#include "../inc/MainMenu.hpp"

namespace s21 {

MainMenu::MainMenu(QWidget* parent)
    : QWidget(parent),
      m_TetrisButton(new QPushButton("Тетрис")),
      m_SnakeButton(new QPushButton("Змейка")),
      m_TitleLabel(new QLabel("Brick Game")),
      m_MainLayout(new QVBoxLayout(this)) {
  setupUI();
  setupConnections();
}

void MainMenu::setupUI() {
  m_MainLayout->setContentsMargins(50, 80, 50, 80);

  m_TitleLabel->setAlignment(Qt::AlignCenter);
  m_TitleLabel->setStyleSheet(
      "QLabel {"
      "    font-size: 32px;"
      "    font-weight: bold;"
      "    color: #2c3e50;"
      "    margin: 30px;"
      "}");

  QString buttonStyle =
      "QPushButton {"
      "    background-color: #3498db;"
      "    color: white;"
      "    border: none;"
      "    padding: 20px 40px;"
      "    font-size: 18px;"
      "    border-radius: 10px;"
      "    min-width: 250px;"
      "    min-height: 60px;"
      "    margin: 15px;"
      "}"
      "QPushButton:hover {"
      "    background-color: #2980b9;"
      "}"
      "QPushButton:pressed {"
      "    background-color: #21618c;"
      "}";

  m_TetrisButton->setStyleSheet(buttonStyle);
  m_SnakeButton->setStyleSheet(buttonStyle);

  m_MainLayout->addWidget(m_TitleLabel, 0, Qt::AlignCenter);
  m_MainLayout->addWidget(m_TetrisButton, 0, Qt::AlignCenter);
  m_MainLayout->addWidget(m_SnakeButton, 0, Qt::AlignCenter);

  setStyleSheet(
      "MainMenu {"
      "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
      "                               stop:0 #667eea, stop:1 #764ba2);"
      "}");
}

void MainMenu::setupConnections() {
  connect(m_TetrisButton, &QPushButton::clicked, this,
          &MainMenu::onTetrisClicked);
  connect(m_SnakeButton, &QPushButton::clicked, this,
          &MainMenu::onSnakeClicked);
}

void MainMenu::onTetrisClicked() { emit tetrisSelected(); }

void MainMenu::onSnakeClicked() { emit snakeSelected(); }

}  // namespace s21