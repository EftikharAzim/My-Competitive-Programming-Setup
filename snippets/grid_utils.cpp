// Grid Utilities - Direction arrays and grid helpers
// Common patterns for grid/matrix problems

#include <bits/stdc++.h>
using namespace std;

// 4-directional movement (up, right, down, left)
const int dx4[4] = {-1, 0, 1, 0};
const int dy4[4] = {0, 1, 0, -1};
const char dir4[4] = {'U', 'R', 'D', 'L'};

// 8-directional movement (includes diagonals)
const int dx8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Knight moves (chess)
const int knight_dx[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
const int knight_dy[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

// Check if position is valid in grid
inline bool is_valid(int x, int y, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

// Convert 2D to 1D index
inline int to_1d(int x, int y, int m) {
    return x * m + y;
}

// Convert 1D to 2D index
inline pair<int, int> to_2d(int idx, int m) {
    return {idx / m, idx % m};
}

// Manhattan distance
inline int manhattan(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Euclidean distance squared (to avoid floating point)
inline long long dist_sq(int x1, int y1, int x2, int y2) {
    long long dx = x1 - x2;
    long long dy = y1 - y2;
    return dx * dx + dy * dy;
}

// Rotate grid 90 degrees clockwise
template <typename T>
vector<vector<T>> rotate_90(const vector<vector<T>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<T>> rotated(m, vector<T>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            rotated[j][n - 1 - i] = grid[i][j];
        }
    }
    return rotated;
}

// Transpose grid
template <typename T>
vector<vector<T>> transpose(const vector<vector<T>>& grid) {
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<T>> trans(m, vector<T>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            trans[j][i] = grid[i][j];
        }
    }
    return trans;
}
