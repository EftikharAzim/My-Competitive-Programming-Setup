// Two Pointers - Usage Examples
// Common patterns for array problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    // Example 1: Two sum in sorted array
    cout << "=== Example 1: Two Sum (Sorted Array) ===\n";
    {
        vector<int> arr = {2, 7, 11, 15};
        int target = 9;
        
        int l = 0, r = arr.size() - 1;
        while (l < r) {
            int sum = arr[l] + arr[r];
            if (sum == target) {
                cout << "Found: [" << l << ", " << r << "] = " 
                     << arr[l] << " + " << arr[r] << "\n";
                break;
            }
            if (sum < target) l++;
            else r--;
        }
    }
    
    // Example 2: Remove duplicates in-place
    cout << "\n=== Example 2: Remove Duplicates ===\n";
    {
        vector<int> arr = {1, 1, 2, 2, 2, 3, 4, 4, 5};
        cout << "Original: ";
        for (int x : arr) cout << x << " ";
        cout << "\n";
        
        int j = 0;
        for (int i = 1; i < (int)arr.size(); i++) {
            if (arr[i] != arr[j]) {
                arr[++j] = arr[i];
            }
        }
        
        cout << "After removing duplicates: ";
        for (int i = 0; i <= j; i++) cout << arr[i] << " ";
        cout << "\n";
        cout << "New length: " << (j + 1) << "\n";
    }
    
    // Example 3: Container with most water
    cout << "\n=== Example 3: Container With Most Water ===\n";
    {
        vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
        
        int l = 0, r = height.size() - 1;
        int max_area = 0;
        
        while (l < r) {
            int area = min(height[l], height[r]) * (r - l);
            max_area = max(max_area, area);
            
            if (height[l] < height[r]) l++;
            else r--;
        }
        
        cout << "Heights: ";
        for (int h : height) cout << h << " ";
        cout << "\nMax area: " << max_area << "\n";
    }
    
    // Example 4: 3Sum (find triplets that sum to 0)
    cout << "\n=== Example 4: 3Sum ===\n";
    {
        vector<int> nums = {-1, 0, 1, 2, -1, -4};
        sort(nums.begin(), nums.end());
        
        vector<vector<int>> result;
        
        for (int i = 0; i < (int)nums.size() - 2; i++) {
            if (i > 0 && nums[i] == nums[i-1]) continue;  // Skip duplicates
            
            int l = i + 1, r = nums.size() - 1;
            int target = -nums[i];
            
            while (l < r) {
                int sum = nums[l] + nums[r];
                if (sum == target) {
                    result.push_back({nums[i], nums[l], nums[r]});
                    
                    // Skip duplicates
                    while (l < r && nums[l] == nums[l+1]) l++;
                    while (l < r && nums[r] == nums[r-1]) r--;
                    l++; r--;
                } else if (sum < target) {
                    l++;
                } else {
                    r--;
                }
            }
        }
        
        cout << "Array: ";
        for (int x : nums) cout << x << " ";
        cout << "\nTriplets that sum to 0:\n";
        for (auto& triplet : result) {
            cout << "[" << triplet[0] << ", " << triplet[1] << ", " << triplet[2] << "]\n";
        }
    }
    
    // Example 5: Sort colors (Dutch National Flag)
    cout << "\n=== Example 5: Sort Colors (0s, 1s, 2s) ===\n";
    {
        vector<int> nums = {2, 0, 2, 1, 1, 0};
        cout << "Original: ";
        for (int x : nums) cout << x << " ";
        cout << "\n";
        
        int l = 0, mid = 0, r = nums.size() - 1;
        
        while (mid <= r) {
            if (nums[mid] == 0) {
                swap(nums[l], nums[mid]);
                l++; mid++;
            } else if (nums[mid] == 1) {
                mid++;
            } else {  // nums[mid] == 2
                swap(nums[mid], nums[r]);
                r--;
            }
        }
        
        cout << "Sorted: ";
        for (int x : nums) cout << x << " ";
        cout << "\n";
    }
    
    return 0;
}

/*
Time Complexity: O(n) for most patterns
Space Complexity: O(1)

Common Patterns:
1. Two pointers moving towards each other (sorted array)
2. Slow and fast pointer (remove duplicates, cycle detection)
3. Sliding window (variable size)
4. Partition (Dutch National Flag)

When to Use:
- Array is sorted or can be sorted
- Need O(1) space solution
- Looking for pairs/triplets
- In-place modifications
- Removing elements

LeetCode Problems:
- LC 1: Two Sum (with hash map)
- LC 15: 3Sum
- LC 11: Container With Most Water
- LC 26: Remove Duplicates from Sorted Array
- LC 75: Sort Colors
- LC 167: Two Sum II - Input Array Is Sorted
*/
