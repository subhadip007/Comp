//Q: https://leetcode.com/problems/find-eventual-safe-states/

// If the SCC has more than one node, all of its nodes are unsafe. in this question because then its a cycle and a node going into a cycle is unsafe
// If it is a single node u, it is safe only if every neighbor is already marked safe. A self-loop makes u its own neighbor, which isn't marked safe yet, so it correctly comes out unsafe.

class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        idx.assign(n, -1);
        low.assign(n, 0);
        onStack.assign(n, false);
        safe.assign(n, false);
        counter = 0;

        for (int i = 0; i < n; i++) {
            if (idx[i] == -1) dfs(i, graph);
        }

        vector<int> res;
        for (int i = 0; i < n; i++) {
            if (safe[i]) res.push_back(i);
        }
        return res;
    }

private:
    vector<int> idx, low, stk;
    vector<bool> onStack, safe;
    int counter;

    void dfs(int u, vector<vector<int>>& graph) {
        idx[u] = low[u] = counter++;
        stk.push_back(u);
        onStack[u] = true;  //This is to keep track what value is present isnide the stack

        for (int v : graph[u]) {
            if (idx[v] == -1) {          //if a child node is not explored
                dfs(v, graph);
                low[u] = min(low[u], low[v]);
            } else if (onStack[v]) {     //if v has already been explored and also its present inside the stack
                low[u] = min(low[u], idx[v]);
            }
        }

        if (low[u] == idx[u]) {          // u is the root of an SCC
            int size = 0;
            while (true) {               //pop all the elements that are part of the scc
                int w = stk.back();
                stk.pop_back();
                onStack[w] = false;
                size++;
                if (w == u) break;
            }
            //This part is for this question specifically
            if (size == 1) {
                // single node: safe iff all neighbors are safe
                bool ok = true;
                for (int v : graph[u]) {
                    if (!safe[v]) { ok = false; break; }
                }
                safe[u] = ok;
            }
            // size > 1: part of a cycle, stays unsafe
        }
    }
};