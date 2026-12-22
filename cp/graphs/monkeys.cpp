//Q: https://codeforces.com/edu/course/2/lesson/7/1/practice/contest/289390/problem/E
//
// The Idea i have is that 1st money is never going to fall so we will create a self edge with itself
// Now what we will do is that we will create the edges from one monkey to another if A is holding the tale of B then A-B(undirected)
// and if someone leaves someones hand we would remove that edge
// we have to just see is that after removing the edge is the actual parent of the node is still 1 or not, if yes then it doesnt fall
// If no then in that momement that node will fall and we have to do  bfs or dfs to get all the nodes which will fall with it and have to fill them
// Now what about left and right hands so the only complexity it offers is that it creates an extra edge thats it, So we can store weight of an edge maybe..lets see
//
//The problem is much harder to implement than I though, the problem is that if you build the graph and then unite and then start to delink it becomes difficult to
// delink, the process to get away with this question is that we need to reverse build the graph from time in reverse order the momenet any node's parent becomes 1
// thats the moment when the that node(monkey) falls off
// Credit: https://xiaoxiauwu.github.io/post/solution/edu_all/


#include <bits/stdc++.h>
using namespace std;


//The rasonale of choosing the min index based DSU is that 1 is never going to fall and is the actual parent of all the
// nodes so we can get away with the assumpution that a smaller index node will always be the parent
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
            if (Fx < Fy) std::swap(Fx, Fy);//让下标大的合并到小的
            F[Fx] = Fy;
        }

        return !ok;
    }
};

void solve() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> L(n + 1), R(n + 1);

    std::multiset<std::pair<int, int>> edgs;
    auto add = [&](int x, int y) {
        if (x > y) edgs.insert({y, x});
        else edgs.insert({x, y});
    };

    auto remove = [&](int x, int y) {
        if (x == -1 || y == -1) return;

        if (x > y) edgs.extract({y, x});  //basically delete it
        else edgs.extract({x, y});
    };

    //In L and R we are storing for each node whats it holding in left/right hand
    // In edgs we are storing waht are the edges in sorted order(parent first then child)
    for (int i = 1; i <= n; i++) {
        std::cin >> L[i] >> R[i];

        if (L[i] != -1) add(L[i], i);
        if (R[i] != -1) add(R[i], i);
    }

    std::vector<std::pair<int, int>> event(m);
    for (auto &[x, y] : event) {
        int p, t;
        std::cin >> p >> t;

        //Left hand
        if (t == 1) {
            if (p > L[p]) x = L[p], y = p;
            else x = p, y = L[p];
            //Removing an edge, as we have saved the edges in sorted order we are finding it by smallest node and higher index node
            remove(p, L[p]);
        } else {
            //right hand
            if (p > R[p]) x = R[p], y = p;
            else x = p, y = R[p];

            remove(p, R[p]);
        }
    }

    //We are building the new graph
    std::vector edg(n + 1, std::vector<int>());
    std::vector<int> fall(n + 1, -1);

    DSU dsu(n + 1);
    dsu.join(0, 1);

    //This join function makes the fall time if the at the passed t, if 0 becomes the parent
    // For example x and y are part of 2 different garaph(lets say x's parent 0 and y's 3) now the
    // parent of x and parent of y are different if we join them and after joining y's parent becomes 0 too
    // so we know that this is the edge that made the y graph to fall so we mark t as the fall time for parent of y(3)
    auto JOIN = [&](int x, int y, int t) {
        int fx = dsu.find(x);
        int fy = dsu.find(y);

        if (fx != fy) {
            dsu.join(fx, fy);

            if (fx > fy) std::swap(fx, fy);

            edg[fx].push_back(fy);

            //Now this is imp here we are only marking the parent of the other graph's fall time as t but all its children might have
            // different values(-1 s) so later we need to do dfs to  propegate this fall time to its children
            if (fx == 0) {
                fall[fy] = t;
            }
        }
    };

    edg[0].push_back(1);

    //we are now iterating over remaining edges and we are trying to join
    // Because after processing these nodes if there parent is still 0 that means these nodes will never fall so -1
    for (auto &[x, y] : edgs) {
        JOIN(x, y, -1);
    }

    //Replaying the events in reverse
    for (int i = m - 1; i >= 0; i--) {
        JOIN(event[i].first, event[i].second, i);
    }

    auto dfs = [&](auto&& self, int now, int from) -> void {
        for (auto &nxt : edg[now]) {
            if (nxt == from) continue;
            fall[nxt] = std::max(fall[nxt], fall[now]);
            self(self, nxt, now);
        }
    };
    //see above why doing dfs
    dfs(dfs, 0, -1);

    for (int i = 1; i <= n; i++) std::cout << fall[i] << "\n";
}
