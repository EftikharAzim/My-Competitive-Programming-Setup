// Grandmaster Template - Complete competitive programming setup
// Includes all essential utilities, macros, and data structures
// Compile: g++ -std=c++20 -O2 -Wall -Wextra solution.cpp

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;

// ======================== FAST I/O ========================
#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr)
#define endl '\n'

// ======================== TYPE ALIASES ========================
using ll = long long;
using ull = unsigned long long;
using u64 = uint64_t;
using u128 = __uint128_t;
using ld = long double;

using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using vvi = vector<vi>;
using vvl = vector<vl>;

// ======================== PBDS ========================
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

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

template <typename K, typename V>
using safe_map = gp_hash_table<K, V, custom_hash>;

// ======================== MACROS ========================
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)

// ======================== CONSTANTS ========================
const int LOG = 20;
const int N = 2e5 + 5;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
const double EPS = 1e-9;
const double PI = acos(-1.0);

// Direction arrays
const int dx4[4] = {-1, 0, 1, 0};
const int dy4[4] = {0, 1, 0, -1};
const int dx8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

// ======================== DEBUG ========================
#ifndef ONLINE_JUDGE
namespace DEBUG {
template <typename T>
concept is_iterable = requires(T&& x) { begin(x); } && !is_same_v<remove_cvref_t<T>, string>;

void print(const char* x) { cerr << x; }
void print(char x) { cerr << "\'" << x << "\'"; }
void print(bool x) { cerr << (x ? "T" : "F"); }
void print(string x) { cerr << "\"" << x << "\""; }

template <typename T>
void print(T&& x) {
    if constexpr (is_iterable<T>) {
        int f = 0;
        cerr << "{";
        for (auto&& i : x) {
            if (f++) cerr << ", ";
            print(i);
        }
        cerr << "}";
    } else if constexpr (requires { x.first; x.second; }) {
        cerr << '(';
        print(x.first);
        cerr << ", ";
        print(x.second);
        cerr << ')';
    } else {
        cerr << x;
    }
}

template <typename T, typename... V>
void printer(const char* names, T&& head, V&&... tail) {
    int bracket = 0, i = 0;
    for (; names[i] != '\0' && (names[i] != ',' || bracket != 0); i++) {
        if (names[i] == '(' || names[i] == '<' || names[i] == '{') bracket++;
        else if (names[i] == ')' || names[i] == '>' || names[i] == '}') bracket--;
    }
    cerr.write(names, i) << " = ";
    print(head);
    if constexpr (sizeof...(tail)) {
        cerr << " | ";
        printer(names + i + 1, tail...);
    } else {
        cerr << "]\n";
    }
}
} // namespace DEBUG
#define debug(...) cerr << "[" << __LINE__ << "] [", DEBUG::printer(#__VA_ARGS__, __VA_ARGS__)
#else
#define debug(...)
#endif

// ======================== UTILITIES ========================
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int randint(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }

template <typename T> T gcd(T a, T b) { return b == 0 ? a : gcd(b, a % b); }
template <typename T> T lcm(T a, T b) { return a / gcd(a, b) * b; }
template <typename T> T ceil_div(T a, T b) { return (a + b - 1) / b; }

inline bool is_valid(int x, int y, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

// ======================== MODULAR ARITHMETIC ========================
inline ll norm(ll x) {
    x %= MOD;
    if (x < 0) x += MOD;
    return x;
}

inline ll mod_add(ll a, ll b) {
    a = norm(a);
    b = norm(b);
    return (a + b >= MOD) ? (a + b - MOD) : (a + b);
}

inline ll mod_mul(ll a, ll b) {
    return (norm(a) * norm(b)) % MOD;
}

inline ll mod_pow(ll base, ll exp, ll mod = MOD) {
    ll result = 1;
    base = norm(base);
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

inline ll mod_inv(ll a) {
    return mod_pow(a, MOD - 2);
}

// ======================== MAIN ========================
void solve() {
    // Your solution here
}

int main() {
    FASTIO;
    
    int tc = 1;
    cin >> tc;
    
    while (tc--) {
        solve();
    }
    
    return 0;
}
