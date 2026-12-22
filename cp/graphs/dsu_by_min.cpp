#include<bits/stdc++.h>

struct DSU {
    std::vector<int> F;
    DSU(int n) : F(n) {
        std::iota(F.begin(), F.end(), 0);
    }
    int find(int x) {
        return F[x] == x ? F[x] : F[x] = find(F[x]);
    }
    bool join(int x, int y) {
        bool ok = (find(x) == find(y));
        int Fx = find(x);
        int Fy = find(y);

        if (Fx != Fy) {
            if (Fx < Fy) std::swap(Fx, Fy); //basically always ensuring the parent of a larger node is always a smaller node index
            F[Fx] = Fy;
        }

        return !ok;
    }
};
