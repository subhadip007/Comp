class Solution {
public:
    unorderd_map<string, string> parent, e2n;
    unordered_map<string, int> rank
    unordered_map<string, unordered_setset<string>> kmap
    // 
    string find(string x){
        if( parent[x] == x) return x;

        return parent[x] = find(parent[x]);
    }

    void merge(string a,string b){
        string u = find(a);
        string v = find(b);

        if(u==v) return;

        if (rank[u] < rank[v]) {
            parent[u] = v;
        } else if (rank[v] < rank[u]) {
            parent[v] = u;
        } else {
            parent[v] = u;
            rank[u]++;
        }
    }

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        for(auto emails:accounts){
            string name = emails[0];
            e2n[emails[1]]=name;
            if(parent.find(emails[1])==emails.end()) parent[emails[1]] = emails[1];
            for(int i=2;i<emails.size();i++){
                e2n[emails[i]]=name;
                //the logic is to populate the parents table
                if(parent.find(emails[i])==emails.end()) parent[emails[i]] = emails[i];
                string u = find(emails[i-1]);
                string v = find(emails[i]);
                
                if(u!=v){
                    merge(u,v);
                    string p  = find(u);
                    kmap[p].insert(u);
                    kmap[p].insert(v);
                }
            }
        }
    }
};