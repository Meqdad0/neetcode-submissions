class Solution {
 public:
  bool validTree(int n, vector<vector<int>>& edges) {
    vector<unordered_set<int>> neighs(n);

    for (const vector<int>& uv : edges) {
      const auto [u, v] = array<int, 2>{uv.front(), uv.back()};
      neighs[u].emplace(v);
      neighs[v].emplace(u);
    }

    vector<pair<int, int>> v{{0, -1}};
    unordered_set<int> s;

    while (!v.empty()) {
      const auto [curr, parent] = v.back();
      v.pop_back();

      if (s.contains(curr)) return false;
      s.emplace(curr);

      for (const int nei : neighs[curr]) if (nei != parent) v.emplace_back(nei, curr);
      

      neighs[curr] = {};
    }

    return s.size() == n;
  }
};