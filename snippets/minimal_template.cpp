// Minimal Competitive Programming Template
// Includes fast I/O, common macros, and essential utilities
// Compile: g++ -std=c++20 -O2 -Wall -Wextra solution.cpp

#include <bits/stdc++.h>
using namespace std;

// ==================== TYPE DEFINITIONS ====================
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;

// ==================== MACROS ====================
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)

// ==================== CONSTANTS ====================
const int INF = 1e9 + 7;
const ll LINF = 1e18 + 7;
const ld EPS = 1e-9;
const ll MOD = 1e9 + 7;

// ==================== FAST I/O ====================
void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

// ==================== DEBUG ====================
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " = " << (x) << endl
#define debug2(x, y) cerr << #x << " = " << (x) << ", " << #y << " = " << (y) << endl
#else
#define debug(x)
#define debug2(x, y)
#endif

// ==================== UTILITY FUNCTIONS ====================
template<typename T>
void print_vector(const vector<T>& v) {
    for (const auto& x : v) cout << x << " ";
    cout << "\n";
}

template<typename T>
T gcd(T a, T b) {
    return b == 0 ? a : gcd(b, a % b);
}

template<typename T>
T lcm(T a, T b) {
    return a / gcd(a, b) * b;
}

// ==================== MAIN ====================
void solve() {
    // Your solution here
    
}

int main() {
    fast_io();
    
    int t = 1;
    cin >> t;
    
    while (t--) {
        solve();
    }
    
    return 0;
}

/*
Usage:
    Type 'cpt' in VS Code and press Tab to insert this template.
    
    Fast I/O is enabled by default.
    Remove 'cin >> t' if single test case.
    
Complexity:
    Fast I/O: O(1) setup, faster input/output
    
Test:
    Compile: g++ -std=c++20 -O2 -Wall -Wextra minimal_template.cpp
    Run: echo "2\n5\n10" | ./a.out
*/
