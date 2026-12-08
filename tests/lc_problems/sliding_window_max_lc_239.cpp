// LeetCode Problem: Sliding Window Maximum
// Problem: LC 239 - Sliding Window Maximum
// Link: https://leetcode.com/problems/sliding-window-maximum/

#include <bits/stdc++.h>
using namespace std;

// Monotonic deque for sliding window maximum
vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    deque<int> dq;  // Stores indices
    vector<int> result;
    
    for (int i = 0; i < (int)nums.size(); i++) {
        // Remove elements outside window
        while (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }
        
        // Remove smaller elements (maintain decreasing order)
        while (!dq.empty() && nums[dq.back()] <= nums[i]) {
            dq.pop_back();
        }
        
        dq.push_back(i);
        
        if (i >= k - 1) {
            result.push_back(nums[dq.front()]);
        }
    }
    return result;
}

int main() {
    // Test case 1: [1,3,-1,-3,5,3,6,7], k = 3
    vector<int> nums1 = {1,3,-1,-3,5,3,6,7};
    vector<int> result1 = maxSlidingWindow(nums1, 3);
    vector<int> expected1 = {3,3,5,5,6,7};
    assert(result1 == expected1);
    
    // Test case 2: [1], k = 1
    vector<int> nums2 = {1};
    vector<int> result2 = maxSlidingWindow(nums2, 1);
    vector<int> expected2 = {1};
    assert(result2 == expected2);
    
    cout << "All tests passed! ✅\n";
    
    return 0;
}

/*
Expected Output:
All tests passed! ✅
*/
