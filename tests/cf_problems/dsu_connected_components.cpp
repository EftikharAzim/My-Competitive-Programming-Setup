// Codeforces Problem: DSU (Disjoint Set Union)
// Problem: Friends and Gifts (CF 1283D - simplified variant)
// Link: https://codeforces.com/problemset/problem/1283/D
// 
// Problem: Given n people, some friendship relations, find connected components
// Input: n (people), m (friendships), then m pairs (u, v)
// Output: Number of connected components

#include <bits/stdc++.h>
using namespace std;

// Include DSU snippet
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

void solve() {
    int n, m;
    cin >> n >> m;
    
    DSU dsu(n);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;  // 0-indexed
        dsu.unite(u, v);
    }
    
    cout << dsu.components << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    // cin >> t;  // Uncomment for multiple test cases
    
    while (t--) {
        solve();
    }
    
    return 0;
}

/*
Sample Input:
5 3
1 2
2 3
4 5

Sample Output:
2

Explanation:
- Component 1: {0, 1, 2} (people 1, 2, 3)
- Component 2: {3, 4} (people 4, 5)
- Total: 2 components
*/
