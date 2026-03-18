#include <QApplication>
#include <QMessageBox>

#include "inc/MainWindow.hpp"

using namespace s21;

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  // работаем через 1 главный виджет
  s21::MainWindow window;
  window.show();

  return app.exec();
}