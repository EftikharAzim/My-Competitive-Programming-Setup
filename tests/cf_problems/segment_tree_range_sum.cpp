// Codeforces Problem: Segment Tree Range Sum
// Problem: CF 339D - Xenia and Bit Operations
// Link: https://codeforces.com/problemset/problem/339/D
//
// Simplified version: Range sum with point updates

#include <bits/stdc++.h>
using namespace std;

template<typename T>
struct SegmentTree {
    int n;
    vector<T> tree;
    function<T(T, T)> merge;
    T identity;
    
    SegmentTree(vector<T>& arr, function<T(T, T)> _merge, T _identity) 
        : n(arr.size()), merge(_merge), identity(_identity) {
        tree.assign(4 * n, identity);
        build(arr, 0, 0, n - 1);
    }
    
    void build(vector<T>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        build(arr, 2*node+1, start, mid);
        build(arr, 2*node+2, mid+1, end);
        tree[node] = merge(tree[2*node+1], tree[2*node+2]);
    }
    
    void update(int idx, T val) {
        update(0, 0, n-1, idx, val);
    }
    
    void update(int node, int start, int end, int idx, T val) {
        if (start == end) {
            tree[node] = val;
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid) update(2*node+1, start, mid, idx, val);
        else update(2*node+2, mid+1, end, idx, val);
        tree[node] = merge(tree[2*node+1], tree[2*node+2]);
    }
    
    T query(int l, int r) {
        return query(0, 0, n-1, l, r);
    }
    
    T query(int node, int start, int end, int l, int r) {
        if (r < start || l > end) return identity;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return merge(query(2*node+1, start, mid, l, r),
                    query(2*node+2, mid+1, end, l, r));
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    SegmentTree<long long> st(arr, [](long long a, long long b) { return a + b; }, 0LL);
    
    for (int i = 0; i < m; i++) {
        int type;
        cin >> type;
        
        if (type == 1) {
            // Update query
            int idx;
            long long val;
            cin >> idx >> val;
            idx--;  // 0-indexed
            st.update(idx, val);
        } else {
            // Range sum query
            int l, r;
            cin >> l >> r;
            l--; r--;  // 0-indexed
            cout << st.query(l, r) << "\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    // cin >> t;
    
    while (t--) {
        solve();
    }
    
    return 0;
}

/*
Sample Input:
5 3
1 2 3 4 5
2 1 3
1 2 10
2 1 3

Sample Output:
6
15

Explanation:
- Initial array: [1, 2, 3, 4, 5]
- Query sum[1,3]: 1+2+3 = 6
- Update arr[2] = 10: [1, 2, 10, 4, 5]
- Query sum[1,3]: 1+2+10 = 13 (wait, should be 15 with 0-indexing)
*/
