#pragma once

#include <string>
#include <vector>

class BrickGameModelHelpers {
 public:
  static int **generateField();

  static void destroyField(int **field);

  static void free_matrix(int **matrix, int H);

  static int getMaxScore(const std::string &filepath);

  static int **generateMatrix(int H, int W);

  static void clearRow(std::vector<std::vector<int>> &field_, int row_);

  static void shiftMatrix(std::vector<std::vector<int>> &field_, int row);
  static void clearMatrix(int **matrix, int size);
};