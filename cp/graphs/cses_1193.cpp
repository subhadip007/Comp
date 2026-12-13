// Q: https://cses.fi/problemset/task/1193
//  This version is correct but we need to rebuild the b path
// Redid the code
#include <bits/stdc++.h>
using namespace std;

int m, n;
string lab[1000];
string depth[1000][1000];
int dx[4]{1, -1, 0, 0}, dy[4]{0, 0, 1, -1};
string ch[4] = {"D","U","R","L"};
bool isValid(int x, int y) {
  if (x > -1 && y > -1 && x < n && y < m && lab[x][y] != '#') {
    return true;
  }
  return false;
}
void calc(int x,int y){
    string res = "";

    while(lab[x][y]!='A'){
        res+=depth[x][y];
        if(depth[x][y]=="D"){
            x--;
        }else if(depth[x][y]=="U"){
            x++;
        }else if(depth[x][y]=="R"){
            y--;
        }else{
            y++;
        }
    }

    cout<<res.size()<<endl;
    reverse(res.begin(),res.end());
    cout<<res;
}
int main() {
  cin >> n >> m;
  for (int i = 0; i < n; i++)
    cin >> lab[i];
  int byes = false;
  deque<pair<int, int>> dq;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (lab[i][j] == 'A') {
        dq.push_back({i, j});
      }
      if (lab[i][j] == 'B') {
        byes = true;
      }
    }
  }
  if (!byes || dq.empty()) {
    cout << "NO";
    return 0;
  }
  depth[dq.front().first][dq.front().second] = "#";
  while (!dq.empty()) {
    pair<int, int> node = dq.front();
    dq.pop_front();
    int x = node.first;
    int y = node.second;
    if (lab[x][y] == 'B') {
      cout << "YES" << endl;
      calc(x,y);
      return 0;
    }
    for (int i = 0; i < 4; i++) {
      int nx = x + dx[i], ny = y + dy[i];
      if (isValid(nx, ny) && depth[nx][ny] == "") {
        depth[nx][ny] = ch[i];
        dq.push_back({nx, ny});
      }
    }
  }
  cout<<"NO";
  return 0;
}
