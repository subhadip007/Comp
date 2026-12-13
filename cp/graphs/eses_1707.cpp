//Q: https://cses.fi/problemset/task/1707
// 
// The idea I can think of is that start from an arbitary node the min answer can be 3 
// So if I find an cycle with is 3 end there if anything more then keep that as a best size and then 
// cancel any other loop that is going on for more than that size or equal to that size
// Do general bfs for each node. Now if we have found a min size before than INT_MAX then any bfs growing more than that we can skip
// 

#include<bits/stdc++.h>
using namespace std;

int m,n;
vector<vector<int>> adj;
int main(){
    cin>>n>>m;
    adj.resize(n);
    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        adj[--u].push_back(--v);
        adj[v].push_back(u);
    }
    int res=INT_MAX;
    
    for(int i=0;i<n;i++){
        queue<tuple<int,int,int>> q;
        
        q.push({0,i,-1});

        while(!q.empty()){
            auto [val,node, p] = q.front();
            q.pop();
            if(node==i&&p!=-1){
                res = min(res,val);
                break;
            }
            //because no point we have smaller loop anyway
            if(val>=res) break;
            for(auto it:adj[node]){
                if(it!=p){
                    q.push({val+1,it,node});
                }
            }
        }
        if (res==3) break;
    }
    cout<< (res==INT_MAX ? -1 : res);
    return 0;
}