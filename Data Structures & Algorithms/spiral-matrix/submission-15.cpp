#include <vector>
#include <array>
#include <ranges>
#include <algorithm>
#include <utility>

using namespace std;

enum class Direction : size_t { RIGHT, DOWN, LEFT, UP, COUNT };

enum class Axis { X, Y };

constexpr size_t DIRECTION_COUNT = to_underlying(Direction::COUNT);

constexpr array<pair<int, int>, DIRECTION_COUNT> directions = {{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

constexpr Axis axis(const Direction direction) {
  return to_underlying(direction) % 2 == 0 ? Axis::X : Axis::Y;
}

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
      const auto [dr, dc] = movement(direction);

      ranges::for_each(views::iota(size_t{0}, count), [&](const auto) {
        r += dr, c += dc;
        result.emplace_back(matrix[r][c]);
      });
    };

    traverse(Direction::RIGHT, cols - 1);

    for (const auto& [i, direction] : views::enumerate(direction_cycle(Direction::DOWN))) {
      if (result.size() == total) break;

      const size_t shrink = i / 2;
      const size_t dimension = axis(direction) == Axis::X ? cols : rows;
      const size_t count = dimension - 1 - shrink;

      traverse(direction, count);
    }

    return result;
  }
};