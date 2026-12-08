// Segment Tree with Lazy Propagation - Range updates and queries
// Time: O(n) build, O(log n) range update/query
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LazySegmentTree {
    int n;
    vector<ll> tree, lazy;
    
    LazySegmentTree(int size) : n(size) {
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }
    
    LazySegmentTree(vector<ll>& arr) : n(arr.size()) {
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(arr, 0, 0, n - 1);
    }
    
    void build(vector<ll>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        build(arr, 2 * node + 1, start, mid);
        build(arr, 2 * node + 2, mid + 1, end);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }
    
    void push(int node, int start, int end) {
        if (lazy[node] != 0) {
            tree[node] += (end - start + 1) * lazy[node];
            if (start != end) {
                lazy[2 * node + 1] += lazy[node];
                lazy[2 * node + 2] += lazy[node];
            }
            lazy[node] = 0;
        }
    }
    
    void range_update(int l, int r, ll val) {
        range_update(0, 0, n - 1, l, r, val);
    }
    
    void range_update(int node, int start, int end, int l, int r, ll val) {
        push(node, start, end);
        if (r < start || end < l) return;
        if (l <= start && end <= r) {
            lazy[node] += val;
            push(node, start, end);
            return;
        }
        int mid = (start + end) / 2;
        range_update(2 * node + 1, start, mid, l, r, val);
        range_update(2 * node + 2, mid + 1, end, l, r, val);
        push(2 * node + 1, start, mid);
        push(2 * node + 2, mid + 1, end);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }
    
    ll range_query(int l, int r) {
        return range_query(0, 0, n - 1, l, r);
    }
    
    ll range_query(int node, int start, int end, int l, int r) {
        push(node, start, end);
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return range_query(2 * node + 1, start, mid, l, r) +
               range_query(2 * node + 2, mid + 1, end, l, r);
    }
};
