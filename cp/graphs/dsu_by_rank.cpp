//DSU By Rank
class Solution {
public:
    vector<int> parent, rank;

    //Uses path compression
    int find(int u) {
        if (parent[u] == u)
            return u;

        return parent[u] = find(parent[u]);
    }

    //does the union
    bool unite(int i, int j) {
        int u = find(i);
        int v = find(j);

        if (u == v)
            return false;
        if (rank[u] < rank[v]) {
            parent[u] = v;
        } else if (rank[v] < rank[u]) {
            parent[v] = u;
        } else {
            parent[v] = u;
            rank[u]++;
        }

        return true;
    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();

        rank.resize(n, 0);
        parent.resize(n);
         for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
        int comp = n;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (isConnected[i][j] == 1) {
                    if(unite(i,j)) comp--;
                }
            }
        }

       return comp;
    }
};