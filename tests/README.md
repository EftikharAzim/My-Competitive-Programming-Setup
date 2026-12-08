# Test Suite and Usage Examples - Quick Reference
## 📁 Directory Structure

```
tests/
├── cf_problems/        # Codeforces problem validations
├── lc_problems/        # LeetCode problem validations
├── usage/              # Usage examples for each snippet
└── run_tests.sh        # Automated test runner
```

## 🚀 Running Tests

### Run All Tests
```bash
cd tests
./run_tests.sh
```

### Run Specific Test
```bash
# Compile and run a specific test
g++ -std=c++20 -O2 lc_problems/trie_lc_208.cpp && ./a.out

# With input file
g++ -std=c++20 -O2 cf_problems/dsu_connected_components.cpp && ./a.out < input.txt
```

### Run Usage Examples
```bash
# Compile and run usage example
g++ -std=c++20 -O2 usage/dsu_usage.cpp && ./a.out
g++ -std=c++20 -O2 usage/segment_tree_usage.cpp && ./a.out
```

## 📚 Usage Examples

Each usage file demonstrates:
- ✅ Common patterns and use cases
- ✅ Multiple examples with explanations
- ✅ Time/space complexity analysis
- ✅ When to use the algorithm
- ✅ Related LeetCode problems

## 🔧 Adding New Tests

### Step 1: Create Test File
```bash
touch tests/lc_problems/my_problem_lc_XXX.cpp
```

### Step 2: Write Test
```cpp
#include <bits/stdc++.h>
using namespace std;

// Include snippet code or copy it here

int main() {
    // Test cases
    assert(solution(input1) == expected1);
    assert(solution(input2) == expected2);
    
    cout << "All tests passed! ✅\n";
    return 0;
}
```

### Step 3: Run Test
```bash
./run_tests.sh  # Automatically picks up new tests
```

## 💡 Tips

- **Compile flags**: Always use `-std=c++20 -O2 -Wall -Wextra`
- **Input**: Use `< input.txt` for CF problems with large input
- **Debugging**: Add `-g` flag and use `lldb` or `gdb`
- **Timeout**: Tests have 2-second timeout in `run_tests.sh`
