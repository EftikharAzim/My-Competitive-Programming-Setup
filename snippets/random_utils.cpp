// Random Utilities - Fast random number generation
// Useful for stress testing and randomized algorithms

#include <bits/stdc++.h>
using namespace std;

// Mersenne Twister with time-based seed
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
mt19937_64 rng64(chrono::steady_clock::now().time_since_epoch().count());

// Random integer in [l, r]
int randint(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

// Random long long in [l, r]
long long randll(long long l, long long r) {
    return uniform_int_distribution<long long>(l, r)(rng64);
}

// Random double in [l, r]
double randdouble(double l, double r) {
    return uniform_real_distribution<double>(l, r)(rng);
}

// Random permutation of [0, n-1]
vector<int> random_permutation(int n) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);
    return perm;
}

// Random array of n integers in [l, r]
vector<int> random_array(int n, int l, int r) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = randint(l, r);
    }
    return arr;
}

// Random tree with n nodes (returns edges)
vector<pair<int, int>> random_tree(int n) {
    vector<pair<int, int>> edges;
    for (int i = 1; i < n; i++) {
        int parent = randint(0, i - 1);
        edges.push_back({parent, i});
    }
    return edges;
}

// Random connected graph with n nodes and m edges
vector<pair<int, int>> random_graph(int n, int m) {
    set<pair<int, int>> edge_set;
    
    // First create a tree to ensure connectivity
    auto tree = random_tree(n);
    for (auto [u, v] : tree) {
        edge_set.insert({min(u, v), max(u, v)});
    }
    
    // Add remaining edges
    while ((int)edge_set.size() < m) {
        int u = randint(0, n - 1);
        int v = randint(0, n - 1);
        if (u != v) {
            edge_set.insert({min(u, v), max(u, v)});
        }
    }
    
    return vector<pair<int, int>>(edge_set.begin(), edge_set.end());
}

// Shuffle array in-place
template <typename T>
void shuffle_array(vector<T>& arr) {
    shuffle(arr.begin(), arr.end(), rng);
}
