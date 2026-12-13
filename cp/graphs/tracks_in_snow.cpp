// Q: https://boi.cses.fi/files/boi2013_day2.pdf ; Tracks in the Snow; baltic
// olympiad of informetica
//  Solution and tests https://boi.cses.fi/tasks.php
//
//  This question is very very interesting one and quite daunting to look at a
//  glance There are 2 key ideas/Observations that we need to solve this
//  question
//  1. The top-left/bottom-right  is the animal that crossed last(will be same)
//  2. Now if you observe we can(have to) consider the whole island of the
//  connected blocks which are same as the top left as one single animal's
//  track, Now what it leaves us that any other type of animal which are
//  connected to the blob but are of different value are of the animal which
//  visited last-1(second last). Similerlay if there are some other blob which
//  are connected to that layer but are of different type are of the animal of
//  thrid last If you look at the solution if will have a good example that the
//  graph it produces is a bipartite graph Now we can do a normal bfs on the
//  graph but it will take O(mn) So one optimization here is that we create
//  edges between similer nodes at weight 0 and if 2 nodes are of different type
//  the edge will have weight 1(because its crossing a island) then we can
//  perform dijikstra to solve this question by getting the max distance

#include <bits/stdc++.h>
using namespace std;
int dx[4]{1, -1, 0, 0}, dy[4]{0, 0, 1, -1};

string snow[4000];
int H, W;
int depth[4000][4000];
bool isValid(int x, int y) {
  if (x >= 0 && y >= 0 && x < H && y < W && snow[x][y] != '.') {
    return true;
  }
  return false;
}
int main() {

  cin >> H >> W;

  for (int i = 0; i < H; i++) {
    cin >> snow[i];
  }

  deque<pair<int, int>> dq;
  dq.push_front({0, 0});
  depth[0][0] = 1;
  int res = 0;
  while (!dq.empty()) {
    pair<int, int> cell = dq.front();
    int x = cell.first;
    int y = cell.second;
    dq.pop_front();
    res = max(res, depth[x][y]);
    for (int i = 0; i < 4; i++) {
      int nx = x + dx[i], ny = y + dy[i];
      // unvisited and valid
      if (isValid(nx, ny) && depth[nx][ny] == 0) {
        if (snow[x][y] == snow[nx][ny]) {
          // Same island
          depth[nx][ny] = depth[x][y];
          dq.push_front({nx, ny});
        } else {
          // new layer
          depth[nx][ny] = depth[x][y] + 1;
          dq.push_back({nx, ny});
        }
      }
    }
  }

  cout << res;
  return 0;
}
