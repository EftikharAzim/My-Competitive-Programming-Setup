// Disjoint Set Union (Union-Find) with Path Compression
// Time: O(α(n)) per operation (inverse Ackermann, nearly constant)
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rank, size;
    int components;
    
    DSU(int n) : parent(n), rank(n, 0), size(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
        if (rank[x] == rank[y]) rank[x]++;
        components--;
        return true;
    }
    
    bool same(int x, int y) {
        return find(x) == find(y);
    }
    
    int get_size(int x) {
        return size[find(x)];
    }
    
    int count_components() {
        return components;
    }
};
