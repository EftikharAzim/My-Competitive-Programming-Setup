// Policy-Based Data Structures (PBDS)
// Ordered set with O(log n) order statistics
// Time: O(log n) for all operations
// Space: O(n)

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

// Ordered set (no duplicates)
// find_by_order(k): returns iterator to k-th element (0-indexed)
// order_of_key(x): returns number of elements strictly less than x
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

// Ordered multiset (allows duplicates) - using pair trick
// IMPORTANT: less_equal with PBDS causes undefined behavior!
// Use pair<T, int> to handle duplicates with unique indices
template <typename T>
struct ordered_multiset {
    tree<pair<T, int>, null_type, less<pair<T, int>>, rb_tree_tag, tree_order_statistics_node_update> t;
    int cnt = 0;
    
    void insert(T x) {
        t.insert({x, cnt++});
    }
    
    void erase(T x) {
        auto it = t.lower_bound({x, 0});
        if (it != t.end() && it->first == x) {
            t.erase(it);
        }
    }
    
    int order_of_key(T x) {
        return t.order_of_key({x, 0});
    }
    
    T find_by_order(int k) {
        return t.find_by_order(k)->first;
    }
    
    int size() {
        return t.size();
    }
};

// Ordered map
template <typename K, typename V>
using ordered_map = tree<K, V, less<K>, rb_tree_tag, tree_order_statistics_node_update>;

// Hash table with custom hash (faster, collision-resistant)
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

// Custom hash for pairs
struct pair_hash {
    template <typename T1, typename T2>
    size_t operator()(const pair<T1, T2>& p) const {
        auto h1 = hash<T1>{}(p.first);
        auto h2 = hash<T2>{}(p.second);
        return h1 ^ (h2 << 1);
    }
};

template <typename K, typename V>
using safe_map = gp_hash_table<K, V, custom_hash>;

template <typename K>
using safe_set = gp_hash_table<K, null_type, custom_hash>;
