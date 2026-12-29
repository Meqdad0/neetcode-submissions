#include <queue>
#include <stack>
#include <concepts>
#include <functional>
#include <type_traits>
#include <vector>

class Solution {
 public:
  bool validTree(const int n, const vector<vector<int>>& edges) {
    if (edges.size() != n - 1) return false;

    vector<vector<int>> neighs(n);

    for (const auto& e : edges) {
      neighs[e[0]].emplace_back(e[1]);
      neighs[e[1]].emplace_back(e[0]);
    }

    int count = 0;

    traverse<Traversal::DFS>(0, neighs, [&](const int curr) { ++count; });

    return count == n;
  }

 private:
  enum class Traversal { DFS, BFS };

  template <Traversal T, typename Process>
    requires std::invocable<Process&, int>
  static void traverse(const int start, const vector<vector<int>>& neighs, Process&& process) {
    using Frontier = std::conditional_t<T == Traversal::DFS, std::stack<int>, std::queue<int>>;

    Frontier nodes;
    vector<bool> visited(neighs.size(), false);

    nodes.push(start);
    visited[start] = true;

    while (!nodes.empty()) {
      const int curr = [&] {
        if constexpr (T == Traversal::DFS)
          return nodes.top();
        else
          return nodes.front();
      }();

      nodes.pop();

      std::invoke(process, curr);

      for (const int nei : neighs[curr]) {
        if (!visited[nei]) {
          visited[nei] = true;
          nodes.push(nei);
        }
      }
    }
  }
};