// Fenwick Tree (Binary Indexed Tree) - Efficient prefix sum queries
// Time: O(log n) per query/update, O(n) build
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct FenwickTree {
    int n;
    vector<ll> tree;
    
    FenwickTree(int size) : n(size), tree(size + 1, 0) {}
    
    FenwickTree(vector<ll>& arr) : n(arr.size()), tree(arr.size() + 1, 0) {
        for (int i = 0; i < n; i++) {
            update(i, arr[i]);  // 0-indexed
        }
    }
    
    // Add val to index idx (0-indexed)
    void update(int idx, ll val) {
        idx++;  // Convert to 1-indexed
        for (; idx <= n; idx += idx & -idx) {
            tree[idx] += val;
        }
    }
    
    // Query sum of [0, idx] (0-indexed, inclusive)
    ll query(int idx) {
        idx++;  // Convert to 1-indexed
        ll sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += tree[idx];
        }
        return sum;
    }
    
    // Query sum of [l, r] (0-indexed, inclusive)
    ll query(int l, int r) {
        if (l > 0) return query(r) - query(l - 1);
        return query(r);
    }
    
    // Get value at single index (0-indexed)
    ll point_query(int idx) {
        return query(idx, idx);
    }
};
