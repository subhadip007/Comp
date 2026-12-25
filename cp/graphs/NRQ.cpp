// Q: https://cses.fi/problemset/task/2101/
//
//  There are multiple ways to solve this question but the teachnique
//  I will use here skips the path compression
//  When we do path compression in the find method we loose some of the info in
//  order to gain efficiency If we skip the path compression it does the union
//  but it still maintains its history to its parent
//  time[x] is when node x got attached to its parent
//  
#include <bits/stdc++.h>
using namespace std;

class DSU {
public:
  vector<int> p, s, time;

  DSU(int n) {
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    s.resize(n, 1);
    time.resize(n, INT_MAX);
  }
  // No path compression
  int find(int node) {
    while (p[node] != node)
      node = p[node];
    return node;
  }
  void unite(int u, int v, int idx) {
    int pu = find(u), pv = find(v);

    if (pu != pv) {
      if (s[pu] < s[pv])
        swap(pu, pv);
      p[pv] = pu;
      s[pu] += s[pv];
      time[pv] = idx;
    }
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m, q;

  cin >> n >> m >> q;

  DSU graph(n);
  for (int i = 1; i <= m; i++) {
    int u, v;
    cin >> u >> v;
    --u;
    --v;
    graph.unite(u, v, i);
  }

  for (int i = 0; i < q; i++) {
    int a, b, res = 0;
    cin >> a >> b;
    a--;
    b--;
    int pa = graph.find(a);
    int pb = graph.find(b);
    //not connected
    if(pa!=pb){
        cout<<-1<<endl;
        continue;
    }

    // Climb from a and b until they meet at a common node.
    // Each step has one decision: which of the two moves up.
    // The one whose edge to its parent is older (smaller time) moves first.
    while(a!=b){
        if(graph.time[a]>graph.time[b]) swap(a,b);
        res = graph.time[a]; // dont need max(res,graph.time[a]) because as we go up towerds root the value increases, becase the childs get added only after parent always;
        a = graph.p[a];
    }
    cout<<res<<endl;
  }

  return 0;
}
