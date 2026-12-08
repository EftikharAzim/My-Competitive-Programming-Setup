// Z-Algorithm for Pattern Matching
// Time: O(n)
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;

vector<int> z_algorithm(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    
    for (int i = 1; i < n; i++) {
        if (i <= r) {
            z[i] = min(r - i + 1, z[i - l]);
        }
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

vector<int> z_search(const string& text, const string& pattern) {
    string combined = pattern + "$" + text;
    vector<int> z = z_algorithm(combined);
    vector<int> matches;
    int m = pattern.size();
    
    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (z[i] == m) {
            matches.push_back(i - m - 1);
        }
    }
    return matches;
}
