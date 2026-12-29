#include <deque>
#include <vector>
#include <algorithm>
#include <functional>

class Solution {
 public:
  bool validTree(const int n, const std::vector<std::vector<int>>& edges) {
    if (edges.size() != n - 1) return false;

    const auto graph = build_graph(n, edges);

    return std::ranges::all_of(traverse<Traversal::DFS>(0, graph), std::identity{});
  }

 private:
  using Graph = std::vector<std::vector<int>>;

  enum class Traversal { DFS, BFS };

  static Graph build_graph(const int n, const std::vector<std::vector<int>>& edges) {
    Graph graph(n);

    for (const auto& edge : edges) {
      graph[edge[0]].emplace_back(edge[1]);
      graph[edge[1]].emplace_back(edge[0]);
    }

    return graph;
  }

  template <Traversal T>
  static std::vector<bool> traverse(const int start, const Graph& graph) {
    std::deque<int> frontier{start};
    std::vector<bool> visited(graph.size(), false);

    visited[start] = true;

    while (!frontier.empty()) {
      const int curr = pop_next<T>(frontier);

      for (const int nei : graph[curr]) {
        if (visited[nei]) continue;

        visited[nei] = true;
        frontier.emplace_back(nei);
      }
    }

    return visited;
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