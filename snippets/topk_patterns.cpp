// Top-K Patterns - Quick select, heaps, frequency
// Time: O(n) average for quick select, O(n log k) for heap
// Space: O(k)

#include <bits/stdc++.h>
using namespace std;

// Quick select - Kth smallest element (0-indexed)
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

// K largest elements using min heap
vector<int> k_largest_heap(vector<int>& arr, int k) {
    priority_queue<int, vector<int>, greater<int>> min_heap;
    
    for (int num : arr) {
        min_heap.push(num);
        if ((int)min_heap.size() > k) {
            min_heap.pop();
        }
    }
    
    vector<int> result;
    while (!min_heap.empty()) {
        result.push_back(min_heap.top());
        min_heap.pop();
    }
    return result;
}

// Top K frequent elements
vector<int> top_k_frequent(vector<int>& arr, int k) {
    unordered_map<int, int> freq;
    for (int num : arr) {
        freq[num]++;
    }
    
    auto cmp = [](pair<int, int>& a, pair<int, int>& b) {
        return a.second > b.second;
    };
    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> min_heap(cmp);
    
    for (auto& [num, count] : freq) {
        min_heap.push({num, count});
        if ((int)min_heap.size() > k) {
            min_heap.pop();
        }
    }
    
    vector<int> result;
    while (!min_heap.empty()) {
        result.push_back(min_heap.top().first);
        min_heap.pop();
    }
    return result;
}
