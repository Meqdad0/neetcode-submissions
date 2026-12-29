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

    const auto get_row = [&matrix](const size_t row, const size_t start, const size_t n) {
      vector<int> v;
      v.reserve(n);

      for (const size_t j : views::iota(start, start + n)) v.emplace_back(matrix[row][j]);

      return v;
    };

    const auto get_col = [&matrix](const size_t col, const size_t start, const size_t n) {
      vector<int> v;
      v.reserve(n);

      for (const size_t i : views::iota(start, start + n)) v.emplace_back(matrix[i][col]);

      return v;
    };

    const auto append = [&result](const vector<int>& values, const bool reversed = false) {
      if (reversed) {
        for (const int value : views::reverse(values)) result.emplace_back(value);
      } else {
        result.insert(result.end(), values.begin(), values.end());
      }
    };

    const size_t layers = ceil_div(min(rows, cols), 2);

    for (const size_t layer : views::iota(size_t{0}, layers)) {
      const size_t top = layer;
      const size_t right = cols - 1 - layer;
      const size_t bottom = rows - 1 - layer;
      const size_t left = layer;

      append(get_row(top, left, right - left + 1));

      if (top == bottom) break;

      append(get_col(right, top + 1, bottom - top));

      if (left == right) break;

      append(get_row(bottom, left, right - left), true);
      append(get_col(left, top + 1, bottom - top - 1), true);
    }

    return result;
  }

 private:
  static constexpr size_t ceil_div(const size_t a, const size_t b) { return a / b + (a % b != 0); }
};