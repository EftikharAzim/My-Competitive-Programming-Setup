// Advanced Debug System
// Automatic pretty-printing for containers, pairs, tuples
// Works with 1D/2D containers, pairs, custom types

#include <bits/stdc++.h>
using namespace std;

#ifndef ONLINE_JUDGE
namespace DEBUG {

// Concept for iterable types
template <typename T>
concept is_iterable = requires(T&& x) { begin(x); } && !is_same_v<remove_cvref_t<T>, string>;

// Print functions
void print(const char* x) { cerr << x; }
void print(char x) { cerr << "\'" << x << "\'"; }
void print(bool x) { cerr << (x ? "true" : "false"); }
void print(string x) { cerr << "\"" << x << "\""; }

template <typename T>
void print(T&& x) {
    if constexpr (is_iterable<T>) {
        if (size(x) && is_iterable<decltype(*(begin(x)))>) {
            // 2D containers
            int f = 0;
            cerr << "\n~~~~~\n";
            for (auto&& i : x) {
                cerr << setw(2) << left << f++;
                print(i);
                cerr << "\n";
            }
            cerr << "~~~~~\n";
        } else {
            // 1D containers
            int f = 0;
            cerr << "{";
            for (auto&& i : x) {
                if (f++) cerr << ", ";
                print(i);
            }
            cerr << "}";
        }
    } else if constexpr (requires { x.first; x.second; }) {
        // Pairs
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
#define dbg(x) debug(x)

#else
#define debug(...)
#define dbg(x)
#endif
