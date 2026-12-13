//Q: https://cses.fi/problemset/task/1668

#include <iostream>
#include <vector>

using namespace std;

vector<int> vis;
vector<vector<int>> adj;

bool paint(int idx,int c){
    vis[idx] = c;

    for(int ne : adj[idx]){
        if(vis[ne]!=0&&vis[ne]==vis[idx]){
            return false;
        }else if(vis[ne]==0){
            int x = paint(ne,c==1?2:1);
            if(!x) return false;
        }
    }

    return true;
}

int main() {
    int n,m;
    cin>>n>>m;
    vis.resize(n,0);
    adj.resize(n);
    for(int i=0;i<m;i++){
        int a,b;
        cin>>a>>b;
        // a--;
        // b--;
        adj[--a].push_back(--b);
        adj[b].push_back(a);
    }
    bool r = true;
    for(int i=0;i<n;i++){
        if(vis[i]==0){
            r &= paint(i,1);
           if(!r) break;
        }
    }

    if(!r){
        cout<<"IMPOSSIBLE";
        return 0;
    } 
    
    for(int i=0;i<n;i++){
        cout<<vis[i]<<" \n"[i==n-1];
    }

    return 0;
}
