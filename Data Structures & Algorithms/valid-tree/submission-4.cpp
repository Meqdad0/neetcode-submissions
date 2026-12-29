class Solution {
public:
    enum class Traversal { DFS, BFS };

    template<Traversal T>
    bool traverse(int start, const vector<vector<int>>& neighs, int n) {
        vector<int> nodes;
        nodes.reserve(n);
        nodes.emplace_back(start);

        vector<uint8_t> visited(n, 0);
        visited[start] = 1;

        int count = 0;

        for (size_t i = 0;
             T == Traversal::DFS ? !nodes.empty() : i < nodes.size();
             ++i) {

            int curr;

            if constexpr (T == Traversal::DFS) {
                curr = nodes.back();
                nodes.pop_back();
            } else {
                curr = nodes[i];
            }

            ++count;

            for (const int nei : neighs[curr]) {
                if (!visited[nei]) {
                    visited[nei] = 1;
                    nodes.emplace_back(nei);
                }
            }
        }

        return count == n;
    }

    bool validTree(int n, vector<vector<int>>& edges) {
        if (edges.size() != n - 1) return false;

        vector<vector<int>> neighs(n);

        for (const auto& e : edges) {
            neighs[e[0]].emplace_back(e[1]);
            neighs[e[1]].emplace_back(e[0]);
        }

        return traverse<Traversal::DFS>(0, neighs, n);
        // return traverse<Traversal::BFS>(0, neighs, n);
    }
};