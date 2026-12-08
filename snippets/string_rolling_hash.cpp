// Polynomial Rolling Hash for String Matching
// Time: O(n) preprocessing, O(1) per hash query
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct RollingHash {
    static const ll MOD = 1e9 + 7;
    static const ll BASE = 31;
    
    vector<ll> hash, pow;
    int n;
    
    RollingHash(const string& s) : n(s.size()) {
        hash.resize(n + 1, 0);
        pow.resize(n + 1, 1);
        
        for (int i = 0; i < n; i++) {
            hash[i + 1] = (hash[i] * BASE + (s[i] - 'a' + 1)) % MOD;
            pow[i + 1] = (pow[i] * BASE) % MOD;
        }
    }
    
    // Get hash of substring [l, r) (0-indexed, exclusive r)
    ll get_hash(int l, int r) {
        ll h = (hash[r] - hash[l] * pow[r - l]) % MOD;
        return (h + MOD) % MOD;
    }
};
