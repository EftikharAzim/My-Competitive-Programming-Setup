// Bit Manipulation - Common tricks and patterns
// Time: O(1) for most operations
// Space: O(1)

#include <bits/stdc++.h>
using namespace std;

// Check if kth bit is set (0-indexed)
bool is_bit_set(int n, int k) {
    return (n >> k) & 1;
}

// Set kth bit
int set_bit(int n, int k) {
    return n | (1 << k);
}

// Clear kth bit
int clear_bit(int n, int k) {
    return n & ~(1 << k);
}

// Toggle kth bit
int toggle_bit(int n, int k) {
    return n ^ (1 << k);
}

// Count set bits (popcount)
int count_set_bits(int n) {
    return __builtin_popcount(n);
}

// Check if power of 2
bool is_power_of_2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

// Get rightmost set bit
int rightmost_set_bit(int n) {
    return n & -n;
}

// Clear rightmost set bit
int clear_rightmost_set_bit(int n) {
    return n & (n - 1);
}

// Generate all subsets
vector<vector<int>> generate_subsets(vector<int>& arr) {
    int n = arr.size();
    vector<vector<int>> subsets;
    
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> subset;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                subset.push_back(arr[i]);
            }
        }
        subsets.push_back(subset);
    }
    return subsets;
}

// XOR of all elements in range [l, r]
int xor_range(int l, int r) {
    auto xor_0_to_n = [](int n) {
        int mod = n % 4;
        if (mod == 0) return n;
        if (mod == 1) return 1;
        if (mod == 2) return n + 1;
        return 0;
    };
    return xor_0_to_n(r) ^ xor_0_to_n(l - 1);
}
