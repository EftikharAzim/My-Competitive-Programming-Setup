// Interval Operations - Merge, overlap, insert
// Time: O(n log n) for merge, O(n) for others
// Space: O(n)

#include <bits/stdc++.h>
using namespace std;

// Merge overlapping intervals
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

// Insert interval and merge
vector<pair<int, int>> insert_interval(vector<pair<int, int>>& intervals, pair<int, int> new_interval) {
    vector<pair<int, int>> result;
    int i = 0, n = intervals.size();
    
    // Add all intervals before new_interval
    while (i < n && intervals[i].second < new_interval.first) {
        result.push_back(intervals[i++]);
    }
    
    // Merge overlapping intervals
    while (i < n && intervals[i].first <= new_interval.second) {
        new_interval.first = min(new_interval.first, intervals[i].first);
        new_interval.second = max(new_interval.second, intervals[i].second);
        i++;
    }
    result.push_back(new_interval);
    
    // Add remaining intervals
    while (i < n) {
        result.push_back(intervals[i++]);
    }
    
    return result;
}

// Check if intervals overlap
bool has_overlap(vector<pair<int, int>>& intervals) {
    sort(intervals.begin(), intervals.end());
    for (int i = 1; i < (int)intervals.size(); i++) {
        if (intervals[i].first < intervals[i-1].second) {
            return true;
        }
    }
    return false;
}
