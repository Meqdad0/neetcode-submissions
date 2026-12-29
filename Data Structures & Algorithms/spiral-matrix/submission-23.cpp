
#include <vector>
#include <ranges>

using namespace std;

class Solution {
 public:
  vector<int> spiralOrder(const vector<vector<int>>& matrix) {
    if (matrix.empty() || matrix.front().empty()) return {};

    const size_t rows = matrix.size();
    const size_t cols = matrix.front().size();

    vector<int> result;
    result.reserve(rows * cols);

    spiral(rows, cols, [&](const size_t r, const size_t c) { result.emplace_back(matrix[r][c]); });

    return result;
  }

 private:
  template <typename Process>
  static void spiral(const size_t rows, const size_t cols, const Process& process) {
    size_t top = 0, bottom = rows;
    size_t left = 0, right = cols;

    while (top < bottom && left < right) {
      for (const size_t c : views::iota(left, right)) process(top, c);
      ++top;

      for (const size_t r : views::iota(top, bottom)) process(r, right - 1);
      --right;

      if (top == bottom || left == right) break;

      for (const size_t c : views::iota(left, right) | views::reverse) process(bottom - 1, c);
      --bottom;

      for (const size_t r : views::iota(top, bottom) | views::reverse) process(r, left);
      ++left;
    }
  }
};
