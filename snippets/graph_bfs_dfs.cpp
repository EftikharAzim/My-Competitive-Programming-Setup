// BFS, DFS, and Topological Sort
// Time: O(V + E) for all
// Space: O(V)

#include <bits/stdc++.h>
using namespace std;

// BFS - shortest path in unweighted graph
vector<int> bfs(int n, vector<vector<int>>& adj, int src) {
    vector<int> dist(n, -1);
    queue<int> q;
    dist[src] = 0;
    q.push(src);
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// DFS with cycle detection
vector<int> color; // 0 = white, 1 = gray, 2 = black
bool has_cycle = false;

void dfs(int u, vector<vector<int>>& adj) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) {
            has_cycle = true;
            return;
        }
        if (color[v] == 0) {
            dfs(v, adj);
        }
    }
    color[u] = 2;
}

// Topological sort (Kahn's algorithm)
vector<int> topological_sort(int n, vector<vector<int>>& adj) {
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            indeg[v]++;
        }
    }
    
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    
    vector<int> topo;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }
    return topo;
}
