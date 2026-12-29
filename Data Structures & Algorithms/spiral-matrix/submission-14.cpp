
#include <vector>
#include <array>
#include <ranges>
#include <algorithm>
#include <utility>

using namespace std;

enum class Direction : size_t { RIGHT, DOWN, LEFT, UP, COUNT };

constexpr size_t DIRECTION_COUNT = to_underlying(Direction::COUNT);

constexpr array<pair<int, int>, DIRECTION_COUNT> directions = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

constexpr size_t axis(const Direction direction) { return to_underlying(direction) % 2; }

constexpr const auto& movement(const Direction direction) {
  return directions[to_underlying(direction)];
}

constexpr auto direction_cycle(const Direction start = Direction::RIGHT) {
  return views::iota(size_t{0}) | views::transform([start](const size_t i) {
           return static_cast<Direction>((to_underlying(start) + i) % DIRECTION_COUNT);
         });
}

class Solution {
 public:
  vector<int> spiralOrder(vector<vector<int>>& matrix) {
    const size_t rows = matrix.size(), cols = matrix.front().size();
    const size_t total = rows * cols;

    vector<int> result;
    result.reserve(total);

    size_t r = 0, c = 0;
    result.emplace_back(matrix[r][c]);

    const auto traverse = [&](const Direction direction, const size_t count) {
      ranges::for_each(views::iota(size_t{0}, count), [&](const auto) {
        r += movement(direction).first;
        c += movement(direction).second;

        result.emplace_back(matrix[r][c]);
      });
    };

    traverse(Direction::RIGHT, cols - 1);

    for (const auto& [iteration, direction] : views::enumerate(direction_cycle(Direction::DOWN))) {
      if (result.size() == total) break;

      const size_t shrink = iteration / 2;
      const size_t dimension = axis(direction) == 0 ? cols : rows;
      const size_t count = dimension - 1 - shrink;

      traverse(direction, count);
    }

    return result;
  }
};
