// LeetCode Problem: Binary Search
// Problem: LC 704 - Binary Search
// Link: https://leetcode.com/problems/binary-search/

#include <bits/stdc++.h>
using namespace std;

// Standard binary search
int binary_search(vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}

int main() {
    // Test case 1: [-1,0,3,5,9,12], target = 9
    vector<int> nums1 = {-1,0,3,5,9,12};
    assert(binary_search(nums1, 9) == 4);
    
    // Test case 2: [-1,0,3,5,9,12], target = 2
    vector<int> nums2 = {-1,0,3,5,9,12};
    assert(binary_search(nums2, 2) == -1);
    
    cout << "All tests passed! ✅\n";
    
    return 0;
}

/*
Expected Output:
All tests passed! ✅
*/
