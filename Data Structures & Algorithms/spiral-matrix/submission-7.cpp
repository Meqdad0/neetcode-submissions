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

    int r = 0, c = -1;

    for (const size_t direction : views::iota(size_t{0})) {
      if (steps[direction % 2] == 0) break;

      ranges::for_each(views::iota(size_t{0}, steps[direction % 2]), [&](const auto) {
        r += directions[direction % directions.size()].first;
        c += directions[direction % directions.size()].second;

        result.emplace_back(matrix[r][c]);
      });

      --steps[direction % 2];
    }

    return result;
  }
};