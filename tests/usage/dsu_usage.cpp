// DSU (Disjoint Set Union) - Usage Examples
// Common patterns and use cases

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rank;
    int components;
    
    DSU(int n) : parent(n), rank(n, 0), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        
        if (rank[px] < rank[py]) swap(px, py);
        parent[py] = px;
        if (rank[px] == rank[py]) rank[px]++;
        components--;
        return true;
    }
    
    bool same(int x, int y) {
        return find(x) == find(y);
    }
};

int main() {
    // Example 1: Finding connected components in a graph
    cout << "=== Example 1: Connected Components ===\n";
    {
        int n = 5;  // 5 nodes
        DSU dsu(n);
        
        // Add edges: 0-1, 1-2, 3-4
        dsu.unite(0, 1);
        dsu.unite(1, 2);
        dsu.unite(3, 4);
        
        cout << "Number of components: " << dsu.components << "\n";  // 2
        cout << "Are 0 and 2 connected? " << (dsu.same(0, 2) ? "Yes" : "No") << "\n";  // Yes
        cout << "Are 0 and 3 connected? " << (dsu.same(0, 3) ? "Yes" : "No") << "\n";  // No
    }
    
    // Example 2: Detecting cycles in undirected graph
    cout << "\n=== Example 2: Cycle Detection ===\n";
    {
        int n = 4;
        DSU dsu(n);
        vector<pair<int, int>> edges = {{0,1}, {1,2}, {2,3}, {3,0}};
        
        bool has_cycle = false;
        for (auto [u, v] : edges) {
            if (dsu.same(u, v)) {
                has_cycle = true;
                cout << "Cycle detected at edge (" << u << ", " << v << ")\n";
                break;
            }
            dsu.unite(u, v);
        }
        
        if (!has_cycle) {
            cout << "No cycle detected\n";
        }
    }
    
    // Example 3: Kruskal's MST algorithm
    cout << "\n=== Example 3: Minimum Spanning Tree (Kruskal) ===\n";
    {
        int n = 4;
        DSU dsu(n);
        
        // Edges: {weight, {u, v}}
        vector<pair<int, pair<int, int>>> edges = {
            {1, {0, 1}},
            {2, {1, 2}},
            {3, {2, 3}},
            {4, {3, 0}},
            {5, {0, 2}}
        };
        
        sort(edges.begin(), edges.end());  // Sort by weight
        
        int mst_weight = 0;
        vector<pair<int, int>> mst_edges;
        
        for (auto [w, edge] : edges) {
            auto [u, v] = edge;
            if (!dsu.same(u, v)) {
                dsu.unite(u, v);
                mst_weight += w;
                mst_edges.push_back({u, v});
            }
        }
        
        cout << "MST Weight: " << mst_weight << "\n";
        cout << "MST Edges: ";
        for (auto [u, v] : mst_edges) {
            cout << "(" << u << "," << v << ") ";
        }
        cout << "\n";
    }
    
    return 0;
}

/*
Time Complexity:
- find(): O(α(n)) amortized (inverse Ackermann, practically O(1))
- unite(): O(α(n)) amortized
- same(): O(α(n)) amortized

Space Complexity: O(n)

Common Use Cases:
1. Finding connected components
2. Cycle detection in undirected graphs
3. Kruskal's MST algorithm
4. Dynamic connectivity queries
5. Image segmentation (flood fill)
*/
