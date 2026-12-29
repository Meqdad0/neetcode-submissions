#include <vector>
#include <ranges>
#include <algorithm>

class Solution {
 public:
  vector<int> spiralOrder(vector<vector<int>>& matrix) {
    const size_t rows = matrix.size();
    const size_t cols = matrix[0].size();

    vector<int> result;
    result.reserve(rows * cols);

    const auto get_row = [&](const size_t row, const size_t start, const size_t n,
                             const bool reversed = false) {
      const auto indices = views::iota(start, start + n);

      if (reversed) {
        for (const size_t j : indices | views::reverse) result.emplace_back(matrix[row][j]);
      } else {
        for (const size_t j : indices) result.emplace_back(matrix[row][j]);
      }
    };

    const auto get_col = [&](const size_t col, const size_t start, const size_t n,
                             const bool reversed = false) {
      const auto indices = views::iota(start, start + n);

      if (reversed) {
        for (const size_t i : indices | views::reverse) result.emplace_back(matrix[i][col]);
      } else {
        for (const size_t i : indices) result.emplace_back(matrix[i][col]);
      }
    };

    const size_t layers = ceil_div(min(rows, cols), 2);

    for (const size_t layer : views::iota(size_t{0}, layers)) {
      const size_t top = layer;
      const size_t bottom = rows - 1 - layer;
      const size_t left = layer;
      const size_t right = cols - 1 - layer;

      get_row(top, left, right - left + 1);

      if (top == bottom) break;

      get_col(right, top + 1, bottom - top);

      if (left == right) break;

      get_row(bottom, left, right - left, true);
      get_col(left, top + 1, bottom - top - 1, true);
    }

    return result;
  }

 private:
  static constexpr size_t ceil_div(const size_t a, const size_t b) { return a / b + (a % b != 0); }
};