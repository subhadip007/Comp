#include <bits/stdc++.h>
using namespace std;


vector<int> parent, size;

    //Uses path compression
    int find(int u) {
        if (parent[u] == u)
            return u;

        return parent[u] = find(parent[u]);
    }
    //union by size
    void unite(int i,int j){
        int u = find(i);
        int v = find(j);

        if(u==v) return;

        int sizeu = size[u];
        int sizev = size[v];

        if(sizeu<sizev){
            parent[u] = v;
            size[v]+=sizeu;
        }else{
            parent[v] = u;
            size[u]+=sizev;
        }
        return;
    }