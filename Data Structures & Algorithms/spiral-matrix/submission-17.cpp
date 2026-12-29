#include <vector>

using namespace std;

class Solution {
 public:
  vector<int> spiralOrder(const vector<vector<int>>& matrix) {
    if (matrix.empty() || matrix.front().empty()) return {};

    const int rows = matrix.size();
    const int cols = matrix.front().size();

    vector<int> result;
    result.reserve(rows * cols);

    spiral(rows, cols, [&](const Position position) {
      const auto [r, c] = position;
      result.emplace_back(matrix[r][c]);
    });

    return result;
  }

 private:
  struct Position {
    int row;
    int col;
  };

  template <typename Process>
  static void spiral(const int rows, const int cols, const Process& process) {
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;

    while (top <= bottom && left <= right) {
      for (int c = left; c <= right; ++c) process(Position{top, c});
      ++top;

      for (int r = top; r <= bottom; ++r) process(Position{r, right});
      --right;

      if (top > bottom || left > right) break;

      for (int c = right; c >= left; --c) process(Position{bottom, c});
      --bottom;

      for (int r = bottom; r >= top; --r) process(Position{r, left});
      ++left;
    }
  }
};