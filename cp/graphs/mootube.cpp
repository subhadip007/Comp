// Q: https://usaco.org/index.php?page=viewproblem2&cpid=789
//
//  First though is that lets do bfs/dfs
//  But that is slow actually total O(N * Q ), too slow
//  I couldnt come up with the dsu approach, I was not very intuitive for me
//
//  Ok after some digging this seems like an intuitation:
//  So if we start to think if our criteria is K, for the query we can remove
//  all the edges which has <K as weight here the weights only determine that
//  what edge would qualify Now if we sort the queries from greater to smaller
//  at the begining all the edges might not qualify then as we lower the values
//  of K we add an edge and do union, we can do union by size here(because it
//  will give us the size pretty fast) as we do union between the edges which
//  gets qualifed by new k values we can perfom find for that query v and get
//  the size-1 to find the answer for that query

#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
  vector<int> p, s;

public:
  DSU(int n) {
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    s.resize(n, 1);
  }
  int find(int node) {
    return node == p[node] ? node : p[node] = find(p[node]);
  }
  void unite(int u, int v) {
    int pu = find(u), pv = find(v);

    if (pu != pv) {
      if (s[pu] < s[pv])
        swap(pu, pv); 
      p[pv] = pu; 
      s[pu] += s[pv];
    }
  }
};

bool comp(tuple<int, int, int> &a, tuple<int, int, int> &b) {
  return get<0>(a) > get<0>(b);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;

  vector<tuple<int, int, int>> edges;
  priority_queue<tuple<int, int, int>> pq;
  for (int i = 0; i < n - 1; i++) {
    int u, v, w;
    cin >> u >> v >> w;
    edges.push_back({w, u, v});
  }
  for (int i = 0; i < q; i++) {
    int k, v;
    cin >> k >> v;
    pq.push({k, v, i});
  }

  sort(edges.begin(), edges.end(), comp);
  vector<int> res(q, 0);
  int i = 0;
  DSU mt(n + 1);
  while (!pq.empty()) {
    auto [k, node, idx] = pq.top();
    pq.pop();
    while (i < n - 1 && get<0>(edges[i]) >= k) {
      mt.unite(get<1>(edges[i]), get<2>(edges[i]));
      i++;
    }
    res[idx] = mt.s[mt.find(node)] - 1;
    ;
  }

  for (auto it : res)
    cout << it << endl;
  return 0;
}
