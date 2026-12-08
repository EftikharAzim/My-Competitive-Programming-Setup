// Sliding Window - Usage Examples
// Common patterns for substring and subarray problems

#include <bits/stdc++.h>
using namespace std;

// Pattern 1: Fixed-size window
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

// Pattern 2: Variable-size window (at most K distinct)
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

// Pattern 3: Minimum window substring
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

int main() {
    // Example 1: Maximum sum of subarray of size k
    cout << "=== Example 1: Max Sum Fixed Window ===\n";
    {
        vector<int> arr = {2, 1, 5, 1, 3, 2};
        int k = 3;
        cout << "Array: [2, 1, 5, 1, 3, 2], k=" << k << "\n";
        cout << "Max sum: " << max_sum_fixed_window(arr, k) << "\n";  // 9 (5+1+3)
    }
    
    // Example 2: Longest substring with at most K distinct characters
    cout << "\n=== Example 2: Longest Substring K Distinct ===\n";
    {
        string s = "eceba";
        int k = 2;
        cout << "String: \"" << s << "\", k=" << k << "\n";
        cout << "Longest length: " << longest_substring_k_distinct(s, k) << "\n";  // 3 ("ece")
    }
    
    // Example 3: Minimum window substring
    cout << "\n=== Example 3: Minimum Window Substring ===\n";
    {
        string s = "ADOBECODEBANC";
        string t = "ABC";
        cout << "String: \"" << s << "\", Pattern: \"" << t << "\"\n";
        cout << "Minimum window: \"" << min_window_substring(s, t) << "\"\n";  // "BANC"
    }
    
    // Example 4: Longest substring without repeating characters
    cout << "\n=== Example 4: Longest Substring No Repeat ===\n";
    {
        string s = "abcabcbb";
        unordered_set<char> seen;
        int l = 0, max_len = 0;
        
        for (int r = 0; r < (int)s.size(); r++) {
            while (seen.count(s[r])) {
                seen.erase(s[l]);
                l++;
            }
            seen.insert(s[r]);
            max_len = max(max_len, r - l + 1);
        }
        
        cout << "String: \"" << s << "\"\n";
        cout << "Longest length: " << max_len << "\n";  // 3 ("abc")
    }
    
    return 0;
}

/*
Time Complexity: O(n) for all patterns
Space Complexity: O(k) where k is window size or distinct elements

Common Patterns:
1. Fixed-size window: Track sum/max/min in window of size k
2. Variable-size window: Expand right, shrink left when condition violated
3. Two pointers: Both move in same direction, never backtrack
4. Frequency map: Track character/element counts in window

When to Use:
- Subarray/substring problems
- "Longest/shortest satisfying condition"
- "At most K distinct elements"
- "Contains all characters of pattern"
- Optimization problems on contiguous sequences

LeetCode Problems:
- LC 3: Longest Substring Without Repeating Characters
- LC 76: Minimum Window Substring
- LC 209: Minimum Size Subarray Sum
- LC 424: Longest Repeating Character Replacement
- LC 567: Permutation in String
*/
