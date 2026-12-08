// Sparse Table - Range Min/Max Queries (immutable)
// Time: O(n log n) preprocessing, O(1) per query
// Space: O(n log n)

#include <bits/stdc++.h>
using namespace std;

template<typename T>
struct SparseTable {
    int n, LOG;
    vector<vector<T>> table;
    function<T(T, T)> op;
    
    SparseTable(vector<T>& arr, function<T(T, T)> _op) : n(arr.size()), op(_op) {
        LOG = ceil(log2(n)) + 1;
        table.assign(LOG, vector<T>(n));
        
        for (int i = 0; i < n; i++) {
            table[0][i] = arr[i];
        }
        
        for (int k = 1; k < LOG; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                table[k][i] = op(table[k-1][i], table[k-1][i + (1 << (k-1))]);
            }
        }
    }
    
    T query(int l, int r) {
        int k = __lg(r - l + 1);
        return op(table[k][l], table[k][r - (1 << k) + 1]);
    }
};
