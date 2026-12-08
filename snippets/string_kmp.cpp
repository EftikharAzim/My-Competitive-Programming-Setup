// KMP (Knuth-Morris-Pratt) Pattern Matching
// Time: O(n + m) where n = text length, m = pattern length
// Space: O(m)

#include <bits/stdc++.h>
using namespace std;

vector<int> compute_lps(const string& pattern) {
    int m = pattern.size();
    vector<int> lps(m, 0);
    int len = 0;
    
    for (int i = 1; i < m; i++) {
        while (len > 0 && pattern[i] != pattern[len]) {
            len = lps[len - 1];
        }
        if (pattern[i] == pattern[len]) {
            len++;
        }
        lps[i] = len;
    }
    return lps;
}

vector<int> kmp_search(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    vector<int> lps = compute_lps(pattern);
    vector<int> matches;
    
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }
        if (j == m) {
            matches.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return matches;
}
