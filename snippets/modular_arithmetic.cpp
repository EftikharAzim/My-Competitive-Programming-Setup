// Modular Arithmetic - Fast and safe modular operations
// Time: O(1) for add/sub/mul, O(log exp) for pow
// Space: O(1)

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

// Normalize to [0, MOD) - single pass
inline long long norm(long long x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return x;
}

// Modular addition (optimized)
inline long long mod_add(long long a, long long b) {
    a = norm(a);
    b = norm(b);
    return (a + b >= MOD) ? (a + b - MOD) : (a + b);
}

// Modular subtraction (optimized)
inline long long mod_sub(long long a, long long b) {
    a = norm(a);
    b = norm(b);
    return (a >= b) ? (a - b) : (a - b + MOD);
}

// Modular multiplication (safe for large numbers, uses __int128 to prevent overflow)
inline long long mod_mul(long long a, long long b) {
    return (__int128)norm(a) * norm(b) % MOD;
}

// Modular exponentiation: base^exp % mod
inline long long mod_pow(long long base, long long exp, long long mod = MOD) {
    long long result = 1;
    base = norm(base);
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// Modular inverse using Fermat's little theorem (MOD must be prime)
inline long long mod_inv(long long a) {
    return mod_pow(a, MOD - 2);
}

// Modular division: a / b % MOD
inline long long mod_div(long long a, long long b) {
    return mod_mul(a, mod_inv(b));
}

// Precompute factorials and inverse factorials for combinatorics
vector<long long> fact, inv_fact;

void precompute_factorials(int n) {
    fact.resize(n + 1);
    inv_fact.resize(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) {
        fact[i] = mod_mul(fact[i - 1], i);
    }
    inv_fact[n] = mod_inv(fact[n]);
    for (int i = n - 1; i >= 0; i--) {
        inv_fact[i] = mod_mul(inv_fact[i + 1], i + 1);
    }
}

// nCr % MOD (requires precompute_factorials)
inline long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mod_mul(fact[n], mod_mul(inv_fact[r], inv_fact[n - r]));
}

// nPr % MOD (requires precompute_factorials)
inline long long nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mod_mul(fact[n], inv_fact[n - r]);
}
