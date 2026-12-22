#include <bits/stdc++.h>
using namespace std;


class DSU {
public:
  vector<int> p, s;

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