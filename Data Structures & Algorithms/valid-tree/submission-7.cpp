#include <deque>
#include <vector>
#include <concepts>
#include <functional>
#include <cstddef>

class Solution {
 public:
  bool validTree(const int n, const std::vector<std::vector<int>>& edges) {
    if (edges.size() != n - 1) return false;

    std::vector<std::vector<int>> neighs(n);

    for (const auto& e : edges) {
      neighs[e[0]].emplace_back(e[1]);
      neighs[e[1]].emplace_back(e[0]);
    }

    return traverse<Traversal::DFS>(0, neighs) == n;
  }

 private:
  enum class Traversal { DFS, BFS };

  template <Traversal T, typename Process = std::identity>
    requires std::invocable<Process&, const int&>
  static std::size_t traverse(const int start, const std::vector<std::vector<int>>& neighs,
                              Process&& process = {}) {
    std::deque<int> nodes{start};
    std::vector<bool> visited(neighs.size(), false);

    visited[start] = true;
    std::size_t count = 0;

    while (!nodes.empty()) {
      const int curr = pop_next<T>(nodes);

      ++count;
      std::invoke(process, curr);

      for (const int nei : neighs[curr]) {
        if (!visited[nei]) {
          visited[nei] = true;
          nodes.emplace_back(nei);
        }
      }
    }

    return count;
  }

  template <Traversal T>
  static int pop_next(std::deque<int>& nodes) {
    if constexpr (T == Traversal::DFS) {
      const int node = nodes.back();
      nodes.pop_back();
      return node;
    } else {
      const int node = nodes.front();
      nodes.pop_front();
      return node;
    }
  }
};