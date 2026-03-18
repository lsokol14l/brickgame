#include "BrickGameModelHelpers.hpp"

#include <fstream>
#include <iostream>

#include "../../../inc/fsm.hpp"

int** BrickGameModelHelpers::generateField() {
  int** matrix = nullptr;
  int i = 0;

  try {
    matrix = new int*[FIELD_HEIGHT];
    for (; i < FIELD_HEIGHT; ++i) matrix[i] = new int[FIELD_WIDTH]();
  } catch (const std::bad_alloc& e) {
    for (int j = 0; j != i; ++j) delete[] matrix[j];
    if (matrix) delete[] matrix;

    std::cerr << "Не хватило памяти для создания матрицы!" << e.what()
              << std::endl;
    throw;
  }

  return matrix;
}

void BrickGameModelHelpers::destroyField(int** field) {
  if (field) {
    for (int i = 0; i < FIELD_HEIGHT; ++i) {
      delete[] field[i];
    }

    delete[] field;
  }
}

int BrickGameModelHelpers::getMaxScore(const std::string& filepath) {
  int score = 0;
  std::ifstream f(filepath);

  if (f.is_open()) {
    f >> score;
    f.close();
  }

  return score;
}

int** BrickGameModelHelpers::generateMatrix(int H, int W) {
  int** matrix = nullptr;

  try {
    matrix = new int*[H];

    for (int i = 0; i < H; i++) {
      matrix[i] = new int[W]();
    }

    return matrix;
  } catch (const std::bad_alloc& e) {
    if (matrix != nullptr) {
      for (int i = 0; i < H; i++) {
        delete[] matrix[i];
      }
      delete[] matrix;
    }
    std::cerr << "Не хватило памяти для создания матрицы!" << e.what()
              << std::endl;
    throw;
  }
}

void BrickGameModelHelpers::free_matrix(int** matrix, int H) {
  for (int i = 0; i < H; i++) {
    delete[] matrix[i];
  }
  delete[] matrix;
}

void BrickGameModelHelpers::clearRow(std::vector<std::vector<int>>& field_,
                                     int row_) {
  for (int j = 0; j < FIELD_WIDTH; ++j) field_[row_][j] = 0;
}

void BrickGameModelHelpers::shiftMatrix(std::vector<std::vector<int>>& field_,
                                        int row) {
  for (int i = row; i > 0; i--) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      field_[i][j] = field_[i - 1][j];
    }
  }
}

void BrickGameModelHelpers::clearMatrix(int** matrix, int size) {
  for (int i = 0; i < size; ++i)
    for (int j = 0; j < size; ++j) matrix[i][j] = 0;
}