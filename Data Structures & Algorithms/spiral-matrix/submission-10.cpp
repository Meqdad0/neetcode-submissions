
#include <vector>
#include <array>
#include <ranges>
#include <algorithm>
#include <utility>

using namespace std;

enum class Direction : size_t { RIGHT, DOWN, LEFT, UP, COUNT };

constexpr size_t DIRECTION_COUNT = static_cast<size_t>(Direction::COUNT);

constexpr array<pair<int, int>, DIRECTION_COUNT> directions = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

constexpr auto direction_cycle(const Direction start = Direction::RIGHT) {
  return views::iota(size_t{0}) | views::transform([start](const size_t i) {
           return static_cast<Direction>((static_cast<size_t>(start) + i) % DIRECTION_COUNT);
         });
}

class Solution {
 public:
  vector<int> spiralOrder(vector<vector<int>>& matrix) {
    const size_t rows = matrix.size(), cols = matrix.front().size();

    vector<int> result;
    result.reserve(rows * cols);

    size_t r = 0, c = 0;
    result.emplace_back(matrix[r][c]);

    array<size_t, 2> steps = {cols - 1, rows - 1};

    const auto traverse = [&](const Direction direction) {
      const size_t axis = static_cast<size_t>(direction) % 2;

      ranges::for_each(views::iota(size_t{0}, steps[axis]), [&](const auto) {
        r += directions[static_cast<size_t>(direction)].first;
        c += directions[static_cast<size_t>(direction)].second;

        result.emplace_back(matrix[r][c]);
      });
    };

    traverse(Direction::RIGHT);

    for (const Direction direction : direction_cycle(Direction::DOWN)) {
      const size_t axis = static_cast<size_t>(direction) % 2;

      if (steps[axis] == 0) break;

      traverse(direction);
      --steps[axis];
    }

    return result;
  }
};
