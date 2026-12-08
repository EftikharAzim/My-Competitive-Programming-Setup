// Sliding Window - Fixed and variable size patterns
// Time: O(n)
// Space: O(k) for window size k

#include <bits/stdc++.h>
using namespace std;

// Maximum sum of subarray of size k
long long max_sum_fixed_window(vector<int>& arr, int k) {
    if ((int)arr.size() < k) return 0;
    
    long long sum = 0, max_sum = 0;
    for (int i = 0; i < k; i++) {
        sum += arr[i];
    }
    max_sum = sum;
    
    for (int i = k; i < (int)arr.size(); i++) {
        sum += arr[i] - arr[i - k];
        max_sum = max(max_sum, sum);
    }
    return max_sum;
}

// Longest substring with at most k distinct characters
int longest_substring_k_distinct(string s, int k) {
    unordered_map<char, int> freq;
    int l = 0, max_len = 0;
    
    for (int r = 0; r < (int)s.size(); r++) {
        freq[s[r]]++;
        
        while ((int)freq.size() > k) {
            freq[s[l]]--;
            if (freq[s[l]] == 0) {
                freq.erase(s[l]);
            }
            l++;
        }
        max_len = max(max_len, r - l + 1);
    }
    return max_len;
}

// Minimum window substring containing all characters of pattern
string min_window_substring(string s, string t) {
    if (t.size() > s.size()) return "";
    
    unordered_map<char, int> target, window;
    for (char c : t) target[c]++;
    
    int l = 0, min_len = INT_MAX, min_start = 0;
    int required = target.size(), formed = 0;
    
    for (int r = 0; r < (int)s.size(); r++) {
        char c = s[r];
        window[c]++;
        if (target.count(c) && window[c] == target[c]) {
            formed++;
        }
        
        while (l <= r && formed == required) {
            if (r - l + 1 < min_len) {
                min_len = r - l + 1;
                min_start = l;
            }
            
            char left_char = s[l];
            window[left_char]--;
            if (target.count(left_char) && window[left_char] < target[left_char]) {
                formed--;
            }
            l++;
        }
    }
    
    return min_len == INT_MAX ? "" : s.substr(min_start, min_len);
}
