// LeetCode Problem: Merge Intervals
// Problem: LC 56 - Merge Intervals
// Link: https://leetcode.com/problems/merge-intervals/

#include <bits/stdc++.h>
using namespace std;

// Include Intervals snippet
vector<pair<int, int>> merge_intervals(vector<pair<int, int>>& intervals) {
    if (intervals.empty()) return {};
    
    sort(intervals.begin(), intervals.end());
    vector<pair<int, int>> merged;
    merged.push_back(intervals[0]);
    
    for (int i = 1; i < (int)intervals.size(); i++) {
        if (intervals[i].first <= merged.back().second) {
            merged.back().second = max(merged.back().second, intervals[i].second);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

int main() {
    // Test case 1: [[1,3],[2,6],[8,10],[15,18]]
    vector<pair<int, int>> intervals1 = {{1,3}, {2,6}, {8,10}, {15,18}};
    auto result1 = merge_intervals(intervals1);
    
    vector<pair<int, int>> expected1 = {{1,6}, {8,10}, {15,18}};
    assert(result1 == expected1);
    
    // Test case 2: [[1,4],[4,5]]
    vector<pair<int, int>> intervals2 = {{1,4}, {4,5}};
    auto result2 = merge_intervals(intervals2);
    
    vector<pair<int, int>> expected2 = {{1,5}};
    assert(result2 == expected2);
    
    cout << "All tests passed! ✅\n";
    
    return 0;
}

/*
Expected Output:
All tests passed! ✅
*/
