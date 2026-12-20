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

int main(){
    int n,m;
    cin>>n>>m;
    vector<int> adjA[n][26];
    bool vis[n][n];
    bool isEdge[n][n];
      //This is to avoid the inf. cycle
    memset(vis, false, sizeof(vis));
    memset(isEdge, false, sizeof(isEdge));
    for(int i=0;i<m;i++){
        int u,v;
        char c;
        cin>>u>>v>>c;
        int x = c-'a';
        adjA[--u][x].push_back(--v);
        adjA[v][x].push_back(u);
        isEdge[u][v] = true;
    }
    queue<tuple<int,int,int>> q;
    q.push({0,n-1,0});
    int res = INT_MAX;
    while(!q.empty()){
        auto [u,v,d] = q.front();
        q.pop();
        if(vis[u][v]==1){
            //Skip inf. cycle
            continue;
        }
        if(u==v||isEdge[u][v]){
            if(u==v) res = min(res,d);
            if(isEdge[u][v]) res= min(res,d+1);
            break;
        }
        for(int i=0;i<26;i++){
        int szu = adjA[u][i].size();
        int szv = adjA[v][i].size();
            if(szu&&szv){
                for(int k=0;k<szu;k++){
                    for(int l=0;l<szv;l++){
                        q.push({adjA[u][i][k],adjA[v][i][l],d+2});
                    }
                }
            }
        }
    }
    cout<<(res==INT_MAX?-1:res);
    return 0;
}