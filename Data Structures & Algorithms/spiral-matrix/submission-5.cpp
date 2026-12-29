#include <vector>
#include <array>
#include <ranges>

class Solution {
 public:
  vector<int> spiralOrder(vector<vector<int>>& matrix) {
    const size_t rows = matrix.size(), cols = matrix.front().size();

    vector<int> result;
    result.reserve(rows * cols);

    constexpr array<pair<int, int>, 4> directions = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

    array<size_t, 2> steps = {cols, rows - 1};

    int r = 0;
    int c = -1;
    size_t direction = 0;

    while (steps[direction % 2] > 0) {
      const size_t count = steps[direction % 2];

      for ([[maybe_unused]] const size_t step : views::iota(size_t{0}, count)) {
        const auto [dr, dc] = directions[direction];

        r += dr;
        c += dc;

        result.emplace_back(matrix[r][c]);
      }

      --steps[direction % 2];
      direction = (direction + 1) % directions.size();
    }

    return result;
  }
};