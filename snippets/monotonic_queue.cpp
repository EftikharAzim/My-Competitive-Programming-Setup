// Monotonic Queue/Stack - Sliding window min/max
// Time: O(n) amortized
// Space: O(k) for window size k

#include <bits/stdc++.h>
using namespace std;

// Sliding window maximum using monotonic deque
vector<int> sliding_window_maximum(vector<int>& arr, int k) {
    deque<int> dq; // Stores indices
    vector<int> result;
    
    for (int i = 0; i < (int)arr.size(); i++) {
        // Remove elements outside window
        while (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }
        
        // Remove smaller elements (maintain decreasing order)
        while (!dq.empty() && arr[dq.back()] <= arr[i]) {
            dq.pop_back();
        }
        
        dq.push_back(i);
        
        if (i >= k - 1) {
            result.push_back(arr[dq.front()]);
        }
    }
    return result;
}

// Next greater element using monotonic stack
vector<int> next_greater_element(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st; // Stores indices
    
    for (int i = 0; i < n; i++) {
        while (!st.empty() && arr[st.top()] < arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }
    return result;
}

// Largest rectangle in histogram
long long largest_rectangle_histogram(vector<int>& heights) {
    stack<int> st;
    long long max_area = 0;
    int n = heights.size();
    
    for (int i = 0; i < n; i++) {
        while (!st.empty() && heights[st.top()] > heights[i]) {
            int h = heights[st.top()];
            st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            max_area = max(max_area, (long long)h * width);
        }
        st.push(i);
    }
    
    while (!st.empty()) {
        int h = heights[st.top()];
        st.pop();
        int width = st.empty() ? n : n - st.top() - 1;
        max_area = max(max_area, (long long)h * width);
    }
    
    return max_area;
}
