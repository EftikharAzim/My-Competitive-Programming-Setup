// Fenwick Tree (Binary Indexed Tree) - Usage Examples
// Common patterns for prefix sums and range queries

#include <bits/stdc++.h>
using namespace std;

struct FenwickTree {
    int n;
    vector<long long> tree;
    
    FenwickTree(int _n) : n(_n), tree(_n + 1, 0) {}
    
    FenwickTree(vector<int>& arr) : n(arr.size()), tree(arr.size() + 1, 0) {
        for (int i = 0; i < n; i++) {
            update(i, arr[i]);
        }
    }
    
    void update(int idx, long long delta) {
        idx++;  // 1-indexed
        while (idx <= n) {
            tree[idx] += delta;
            idx += idx & (-idx);
        }
    }
    
    long long query(int idx) {
        idx++;  // 1-indexed
        long long sum = 0;
        while (idx > 0) {
            sum += tree[idx];
            idx -= idx & (-idx);
        }
        return sum;
    }
    
    long long range_query(int l, int r) {
        if (l > 0) return query(r) - query(l - 1);
        return query(r);
    }
};

int main() {
    // Example 1: Prefix sum queries
    cout << "=== Example 1: Prefix Sum Queries ===\n";
    {
        vector<int> arr = {3, 2, -1, 6, 5, 4, -3, 3, 7, 2};
        FenwickTree ft(arr);
        
        cout << "Array: ";
        for (int x : arr) cout << x << " ";
        cout << "\n";
        
        cout << "Prefix sum [0, 4]: " << ft.query(4) << "\n";  // 3+2-1+6+5 = 15
        cout << "Prefix sum [0, 7]: " << ft.query(7) << "\n";  // sum of first 8 elements
        
        cout << "Range sum [2, 5]: " << ft.range_query(2, 5) << "\n";  // -1+6+5+4 = 14
    }
    
    // Example 2: Point updates
    cout << "\n=== Example 2: Point Updates ===\n";
    {
        vector<int> arr = {1, 2, 3, 4, 5};
        FenwickTree ft(arr);
        
        cout << "Initial sum [0, 4]: " << ft.query(4) << "\n";  // 15
        
        ft.update(2, 7);  // Add 7 to arr[2]: 3 -> 10
        cout << "After adding 7 to arr[2], sum [0, 4]: " << ft.query(4) << "\n";  // 22
        
        ft.update(2, -10);  // Subtract 10 from arr[2]: 10 -> 0
        cout << "After subtracting 10 from arr[2], sum [0, 4]: " << ft.query(4) << "\n";  // 12
    }
    
    // Example 3: Inversion count
    cout << "\n=== Example 3: Inversion Count ===\n";
    {
        vector<int> arr = {5, 2, 6, 1, 3, 4};
        
        // Coordinate compression
        vector<int> sorted_arr = arr;
        sort(sorted_arr.begin(), sorted_arr.end());
        unordered_map<int, int> compress;
        for (int i = 0; i < (int)sorted_arr.size(); i++) {
            compress[sorted_arr[i]] = i;
        }
        
        FenwickTree ft(arr.size());
        long long inversions = 0;
        
        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            int compressed = compress[arr[i]];
            inversions += ft.query(compressed - 1);
            ft.update(compressed, 1);
        }
        
        cout << "Array: ";
        for (int x : arr) cout << x << " ";
        cout << "\nNumber of inversions: " << inversions << "\n";
    }
    
    // Example 4: Range update (using difference array)
    cout << "\n=== Example 4: Range Update (Difference Array) ===\n";
    {
        int n = 5;
        FenwickTree ft(n);
        
        // Range update [l, r] += val using difference array
        auto range_update = [&](int l, int r, int val) {
            ft.update(l, val);
            if (r + 1 < n) ft.update(r + 1, -val);
        };
        
        // Point query in difference array = prefix sum
        auto point_query = [&](int idx) {
            return ft.query(idx);
        };
        
        range_update(1, 3, 5);  // Add 5 to [1, 3]
        range_update(2, 4, 3);  // Add 3 to [2, 4]
        
        cout << "After range updates:\n";
        for (int i = 0; i < n; i++) {
            cout << "arr[" << i << "] = " << point_query(i) << "\n";
        }
    }
    
    return 0;
}

/*
Time Complexity:
- Build: O(n log n)
- Update: O(log n)
- Query: O(log n)

Space Complexity: O(n)

Common Use Cases:
1. Prefix sum queries with point updates
2. Range sum queries
3. Inversion count
4. Range updates (with difference array trick)
5. Order statistics

When to Use:
- Need fast prefix sum queries
- Point updates are frequent
- Simpler than segment tree for sum queries
- 1D range queries only

Advantages over Segment Tree:
- Simpler implementation
- Less memory (n vs 4n)
- Faster constants

LeetCode Problems:
- LC 307: Range Sum Query - Mutable
- LC 315: Count of Smaller Numbers After Self
- LC 493: Reverse Pairs
*/
