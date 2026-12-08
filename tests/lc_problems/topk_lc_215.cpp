// LeetCode Problem: Kth Largest Element
// Problem: LC 215 - Kth Largest Element in an Array
// Link: https://leetcode.com/problems/kth-largest-element-in-an-array/

#include <bits/stdc++.h>
using namespace std;

// Include Top-K snippet (Quick Select)
int quick_select(vector<int>& arr, int k) {
    int left = 0, right = arr.size() - 1;
    
    while (left <= right) {
        int pivot_idx = left + rand() % (right - left + 1);
        swap(arr[pivot_idx], arr[right]);
        int pivot = arr[right];
        
        int i = left;
        for (int j = left; j < right; j++) {
            if (arr[j] < pivot) {
                swap(arr[i], arr[j]);
                i++;
            }
        }
        swap(arr[i], arr[right]);
        
        if (i == k) return arr[i];
        if (i < k) left = i + 1;
        else right = i - 1;
    }
    return arr[left];
}

int findKthLargest(vector<int>& nums, int k) {
    // Kth largest = (n - k)th smallest (0-indexed)
    return quick_select(nums, nums.size() - k);
}

int main() {
    // Test case 1: [3,2,1,5,6,4], k = 2
    vector<int> nums1 = {3,2,1,5,6,4};
    assert(findKthLargest(nums1, 2) == 5);
    
    // Test case 2: [3,2,3,1,2,4,5,5,6], k = 4
    vector<int> nums2 = {3,2,3,1,2,4,5,5,6};
    assert(findKthLargest(nums2, 4) == 4);
    
    cout << "All tests passed! ✅\n";
    
    return 0;
}

/*
Expected Output:
All tests passed! ✅
*/
