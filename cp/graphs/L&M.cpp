// Q: https://atcoder.jp/contests/abc197/tasks/abc197_f
// 
// This is very interesting question that uses multisrc bfs
// So we know there are 2 scenarios in the palindrome odd and even
// 'abc' and 'abba' now as we have to triverse from the start to the end
// We will start the bfs from the 1th and nth node and we will trivese the edges that matches in letter
// Eventually until there is a edge between 2 nodes(even), or our start and end nodes are same
// The way we avoid cycles here is by the enniqueness of the pair of the fornt and the end

#include<bits/stdc++.h>
using namespace std;
const int N = 1000;
vector<int> adjA[N][26];
bool vis[N][N];
bool isEdge[N][N];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
        int u,v;
        char c;
        cin>>u>>v>>c;
        int x = c-'a';
        adjA[--u][x].push_back(--v);
        adjA[v][x].push_back(u);
        isEdge[u][v] = isEdge[v][u] = true;
    }
    queue<tuple<int,int,int>> q;
    q.push({0,n-1,0});
    int res = INT_MAX;
    while(!q.empty()){
        auto [u,v,d] = q.front();
        q.pop();
        if(d >= res) break;
         if(u==v) {res = min(res,d); break;}
        if(isEdge[u][v]) {res= min(res,d+1); continue;}
        for(int i=0;i<26;i++){
        int szu = adjA[u][i].size();
        int szv = adjA[v][i].size();
            if(szu&&szv){
                for(auto k: adjA[u][i]){
                    for(auto l:adjA[v][i] ){
                        if(!vis[k][l]){
                        vis[k][l] = true;
                        q.push({k,l,d+2});
                        }
                    }
                }
            }
        }
    }
    cout<<(res==INT_MAX?-1:res);
    return 0;
}