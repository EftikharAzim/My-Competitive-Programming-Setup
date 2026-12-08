// Binary Search - All variants (first true, last true, real numbers)
// Time: O(log n) for integer, O(iterations) for real
// Space: O(1)

#include <bits/stdc++.h>
using namespace std;

// Find first element where pred(x) is true
template<typename T, typename F>
T binary_search_first_true(T lo, T hi, F pred) {
    while (lo < hi) {
        T mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// Find last element where pred(x) is true
template<typename T, typename F>
T binary_search_last_true(T lo, T hi, F pred) {
    while (lo < hi) {
        T mid = lo + (hi - lo + 1) / 2;
        if (pred(mid)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// Binary search on doubles
double binary_search_real(double lo, double hi, function<bool(double)> pred, int iterations = 100) {
    for (int i = 0; i < iterations; i++) {
        double mid = (lo + hi) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid;
    }
    return lo;
}
