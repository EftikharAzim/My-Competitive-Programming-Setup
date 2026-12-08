// Segment Tree - Generic implementation with customizable merge function
// Time: O(n) build, O(log n) query/update
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template<typename T>
struct SegmentTree {
    int n;
    vector<T> tree;
    T identity;
    function<T(T, T)> merge;
    
    SegmentTree(int size, T id, function<T(T, T)> f) 
        : n(size), identity(id), merge(f) {
        tree.assign(4 * n, identity);
    }
    
    SegmentTree(vector<T>& arr, T id, function<T(T, T)> f) 
        : n(arr.size()), identity(id), merge(f) {
        tree.assign(4 * n, identity);
        build(arr, 0, 0, n - 1);
    }
    
    void build(vector<T>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = start + (end - start) / 2;
        build(arr, 2 * node + 1, start, mid);
        build(arr, 2 * node + 2, mid + 1, end);
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }
    
    void update(int idx, T val) {
        update(0, 0, n - 1, idx, val);
    }
    
    void update(int node, int start, int end, int idx, T val) {
        if (start == end) {
            tree[node] = val;
            return;
        }
        int mid = start + (end - start) / 2;
        if (idx <= mid) {
            update(2 * node + 1, start, mid, idx, val);
        } else {
            update(2 * node + 2, mid + 1, end, idx, val);
        }
        tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
    }
    
    T query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
    
    T query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return identity;
        if (l <= start && end <= r) return tree[node];
        int mid = start + (end - start) / 2;
        T left_val = query(2 * node + 1, start, mid, l, r);
        T right_val = query(2 * node + 2, mid + 1, end, l, r);
        return merge(left_val, right_val);
    }
};
