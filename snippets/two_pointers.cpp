// Two Pointers - Common patterns for arrays
// Time: O(n) for most patterns
// Space: O(1)

#include <bits/stdc++.h>
using namespace std;

// Find pair with target sum in sorted array
pair<int, int> two_sum_sorted(vector<int>& arr, int target) {
    int l = 0, r = arr.size() - 1;
    while (l < r) {
        int sum = arr[l] + arr[r];
        if (sum == target) return {l, r};
        if (sum < target) l++;
        else r--;
    }
    return {-1, -1};
}

// Count pairs with sum <= target
long long count_pairs_sum_le(vector<int>& arr, int target) {
    sort(arr.begin(), arr.end());
    long long count = 0;
    int l = 0, r = arr.size() - 1;
    while (l < r) {
        if (arr[l] + arr[r] <= target) {
            count += (r - l);
            l++;
        } else {
            r--;
        }
    }
    return count;
}

// Remove duplicates in-place (sorted array)
int remove_duplicates(vector<int>& arr) {
    if (arr.empty()) return 0;
    int j = 0;
    for (int i = 1; i < (int)arr.size(); i++) {
        if (arr[i] != arr[j]) {
            arr[++j] = arr[i];
        }
    }
    return j + 1;
}
