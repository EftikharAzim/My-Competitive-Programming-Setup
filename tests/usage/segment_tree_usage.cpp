// Segment Tree - Usage Examples
// Common patterns and use cases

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

int main() {
    // Example 1: Range Sum Query
    cout << "=== Example 1: Range Sum Query ===\n";
    {
        vector<int> arr = {1, 3, 5, 7, 9, 11};
        SegmentTree<int> st(arr, [](int a, int b) { return a + b; }, 0);
        
        cout << "Sum [0, 2]: " << st.query(0, 2) << "\n";  // 1+3+5 = 9
        cout << "Sum [1, 4]: " << st.query(1, 4) << "\n";  // 3+5+7+9 = 24
        
        st.update(2, 10);  // arr[2] = 5 -> 10
        cout << "After update arr[2]=10, Sum [0, 2]: " << st.query(0, 2) << "\n";  // 14
    }
    
    // Example 2: Range Minimum Query
    cout << "\n=== Example 2: Range Minimum Query ===\n";
    {
        vector<int> arr = {5, 2, 8, 1, 9, 3};
        SegmentTree<int> st(arr, [](int a, int b) { return min(a, b); }, INT_MAX);
        
        cout << "Min [0, 3]: " << st.query(0, 3) << "\n";  // min(5,2,8,1) = 1
        cout << "Min [2, 5]: " << st.query(2, 5) << "\n";  // min(8,1,9,3) = 1
        
        st.update(3, 6);  // arr[3] = 1 -> 6
        cout << "After update arr[3]=6, Min [0, 3]: " << st.query(0, 3) << "\n";  // 2
    }
    
    // Example 3: Range Maximum Query
    cout << "\n=== Example 3: Range Maximum Query ===\n";
    {
        vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6};
        SegmentTree<int> st(arr, [](int a, int b) { return max(a, b); }, INT_MIN);
        
        cout << "Max [0, 4]: " << st.query(0, 4) << "\n";  // max(3,1,4,1,5) = 5
        cout << "Max [3, 7]: " << st.query(3, 7) << "\n";  // max(1,5,9,2,6) = 9
    }
    
    // Example 4: Range GCD Query
    cout << "\n=== Example 4: Range GCD Query ===\n";
    {
        vector<int> arr = {12, 18, 24, 30, 36};
        SegmentTree<int> st(arr, [](int a, int b) { return __gcd(a, b); }, 0);
        
        cout << "GCD [0, 2]: " << st.query(0, 2) << "\n";  // gcd(12,18,24) = 6
        cout << "GCD [1, 4]: " << st.query(1, 4) << "\n";  // gcd(18,24,30,36) = 6
    }
    
    return 0;
}

/*
Time Complexity:
- Build: O(n)
- Update: O(log n)
- Query: O(log n)

Space Complexity: O(4n) = O(n)

Common Use Cases:
1. Range sum queries with point updates
2. Range min/max queries
3. Range GCD/LCM queries
4. Finding number of elements in range satisfying condition
5. Persistent data structures (with lazy propagation)

When to Use:
- Need fast range queries (O(log n))
- Need point updates (O(log n))
- Array is static or updates are infrequent
- For range updates, use Lazy Segment Tree
*/
