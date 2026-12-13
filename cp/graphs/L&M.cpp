// Q: https://usaco.org/index.php?page=viewproblem2&cpid=671
//  The question is simple inherently you have L and B and your job is to find
//  the shortest cost to reach B from L Now the edges have 2 type of costs 1 if
//  you are changing the direction from the direction you have recived cost is 0
//  if the next node is alighed with the direction you have recived the
//  light(either vertical or horizontal) The only compllicacy wiith this is the
//  graph creation
//
//  0 : X axis and 1: is denoted to y axis
//  First Job is to thik if we can build a valid graph here so I wass thinking
//  lets start with the B to L
//  had to modify a bit(used some llm ) we need to store both the direction costs, otherwise it will misscalcultae the mimnimum cost to reach a node
//

// #include <bits/stdc++.h>
// using namespace std;

// const int INF = 1e9;

// unordered_map<int, vector<int>> X, Y;
// vector<pair<int, int>> node;

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int n, xl, yl, xb, yb;
//     cin >> n >> xl >> yl >> xb >> yb;

//     node.resize(n + 2);
//     node[0] = {xl, yl};
//     node[1] = {xb, yb};

//     for (int i = 2; i < n + 2; i++) {
//         int x, y;
//         cin >> x >> y;

//         node[i] = {x, y};
//         X[x].push_back(i);
//         Y[y].push_back(i);
//     }

//     if (xl == xb || yl == yb) {
//         cout << 0;
//         return 0;
//     }

//     // dist[node][0] = arrived horizontally
//     // dist[node][1] = arrived vertically
//     vector<array<int, 2>> dist(n + 2,{INT_MAX, INT_MAX});


//     deque<pair<int, int>> dq;

//     // Initialize laser: both directions are possible.
//     dist[0][0] = 0;
//     dist[0][1] = 0;

//     dq.push_front({0, 0});
//     dq.push_front({0, 1});

//     while (!dq.empty()) {
//         auto [u, dir] = dq.front();
//         dq.pop_front();

//         int d = dist[u][dir];

//         // Reached barn
//         if (u == 1) {
//             cout << d << '\n';
//             return 0;
//         }

//         int x = node[u].first;
//         int y = node[u].second;

//         // Continue in the same direction.
//         // Horizontal: same Y
//         // Vertical: same X
//         auto &same = (dir == 0 ? Y[y] : X[x]);

//         // Change direction at current mirror.
//         // Horizontal -> Vertical: same X
//         // Vertical -> Horizontal: same Y
//         auto &other = (dir == 0 ? X[x] : Y[y]);

//         // Same direction: cost 0
//         for (int v : same) {
//             if (dist[v][dir] > d) {
//                 dist[v][dir] = d;
//                 dq.push_front({v, dir});
//             }
//         }

//         // Change direction: cost 1
//         for (int v : other) {
//             int nd = d + 1;
//             int nextDir = 1 - dir;

//             if (dist[v][nextDir] > nd) {
//                 dist[v][nextDir] = nd;
//                 dq.push_back({v, nextDir});
//             }
//         }

//         // Check whether barn is reachable directly.
//         if (dir == 0 && y == yb) {
//             cout << d << '\n';
//             return 0;
//         }

//         if (dir == 1 && x == xb) {
//             cout << d << '\n';
//             return 0;
//         }
//     }

//     cout << -1 << '\n';
//     return 0;
// }

//Optimized
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long xl, yl, xb, yb;
    cin >> n >> xl >> yl >> xb >> yb;

    map<long long, int> X, Y;
    int id = 0;

    // Assign unique IDs to coordinate lines.
    auto getId = [&](map<long long, int>& mp, long long val) {
        if (mp.find(val) == mp.end()) {
            mp[val] = id++;
        }
        return mp[val];
    };

    // Laser and barn coordinates
    int laserX = getId(X, xl);
    int laserY = getId(Y, yl);

    int barnX = getId(X, xb);
    int barnY = getId(Y, yb);

    vector<pair<int, int>> mirrors(n);

    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;

        int xi = getId(X, x);
        int yi = getId(Y, y);

        mirrors[i] = {xi, yi};
    }

    // Build bipartite graph.
    vector<vector<int>> adj(id);

    for (auto [x, y] : mirrors) {
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Multi-source BFS
    vector<int> dist(id, -1);
    queue<int> q;

    dist[laserX] = 0;
    dist[laserY] = 0;

    q.push(laserX);
    if (laserY != laserX)
        q.push(laserY);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    int ans = -1;

    if (dist[barnX] != -1)
        ans = dist[barnX];

    if (dist[barnY] != -1) {
        if (ans == -1)
            ans = dist[barnY];
        else
            ans = min(ans, dist[barnY]);
    }

    cout << ans << '\n';

    return 0;
}

