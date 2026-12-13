//Q: https://cses.fi/problemset/task/1667/

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> dist;

int main(){
    int n,m;

    cin>>n>>m;
    adj.resize(n);
    dist.resize(n,INT_MAX);
    for(int i=0;i<m;i++){
        int a,b;

        cin>>a>>b;

        adj[--a].push_back(--b);
        adj[b].push_back(a);
        
    }
    vector<int> parent(n,0);
    queue<int> q;
    q.push(0);
    dist[0] = 1;
    while(!q.empty()){
        auto item = q.front();
        q.pop();
        for(int& node : adj[item]){
            if(dist[node]==INT_MAX){
                dist[node]=dist[item]+1;
                parent[node] = item;
                q.push(node);
            }
        }
    }
    if(dist[n-1]==INT_MAX){
        cout<<"IMPOSSIBLE";
        return 0;
    }
    vector<int> res;
    res.reserve(n);
    res.push_back(n);
    for(int i=n-1;i>0;){
       res.push_back(parent[i]+1);
       i=parent[i];
    }


    reverse(res.begin(),res.end());
    cout<<res.size()<<endl;
    for (int t : res) cout << t << " ";
    return 0;
}