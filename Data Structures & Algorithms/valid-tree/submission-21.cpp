#include <deque>
#include <vector>

class Solution {
 public:
  bool validTree(const int n, const std::vector<std::vector<int>>& edges) {
    if (edges.size() != n - 1) return false;

    std::vector<std::vector<int>> graph(n);
    for (const auto& edge : edges) {
      graph[edge[0]].emplace_back(edge[1]);
      graph[edge[1]].emplace_back(edge[0]);
    }

    int remaining = n;

    traverse<Traversal::DFS>(0, graph, [&remaining](const int) { --remaining; });

    return remaining == 0;
  }

 private:
  enum class Traversal { DFS, BFS };

  template <Traversal T, typename Process>
  static void traverse(const int start, const std::vector<std::vector<int>>& graph,
                       Process&& process) {
    std::deque<int> frontier{start};
    std::vector<bool> visited(graph.size(), false);

    visited[start] = true;

    while (!frontier.empty()) {
      const int curr = pop_next<T>(frontier);

      process(curr);

      for (const int nei : graph[curr]) {
        if (visited[nei]) continue;

        visited[nei] = true;
        frontier.emplace_back(nei);
      }
    }
  }

  template <Traversal T>
  static int pop_next(std::deque<int>& frontier) {
    if constexpr (T == Traversal::DFS) {
      const int node = frontier.back();
      frontier.pop_back();
      return node;
    } else {
      const int node = frontier.front();
      frontier.pop_front();
      return node;
    }
  }
};