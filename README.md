# Setup

## 🚀 Quick Start

### Prerequisites

**macOS:**
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Or install GCC via Homebrew
brew install gcc
```

**Linux:**
```bash
sudo apt update
sudo apt install build-essential g++ python3
```

**Windows:**
```powershell
# Install MinGW-w64
choco install mingw
```

### Installation

```bash
# Clone repository
git clone <your-repo-url>
cd My-Competitive-Programming-Setup

# Generate VS Code snippets
python3 snippet.py
```

### First Use

1. Open VS Code: `code .`
2. Create `solution.cpp`
3. Type `cpt` + **Tab** → Template appears!
4. Press **Cmd+Shift+B** (macOS) or **Ctrl+Shift+B** (Windows/Linux) to compile

## 💡 Usage

### In VS Code

1. **Insert snippet**: Type prefix (e.g., `cpt-dsu`) + **Tab**
2. **Compile**: **Cmd/Ctrl + Shift + B**
3. **Debug**: **F5** (breakpoints supported)

### Command Line

```bash
# Compile
g++ -std=c++20 -O2 -Wall -Wextra solution.cpp -o solution

# Run
./solution < input.txt

# Or one-liner
g++ -std=c++20 -O2 solution.cpp && ./a.out
```

### List All Snippets

```bash
python3 snippet.py --list
```

---

## 🔧 Adding New Snippets

### Step 1: Create the `.cpp` file

```bash
touch snippets/my_algorithm.cpp
```

```cpp
// My Algorithm - Description
// Time: O(?)
// Space: O(?)

#include <bits/stdc++.h>
using namespace std;

// Your pure algorithm here (no tests, no usage examples)
void my_algorithm() {
    // Implementation
}
```

### Step 2: Update configuration

Edit `snippets/snippets_config.json`:

```json
{
  "name": "CPT My Algorithm",
  "prefix": "cpt-myalgo",
  "file": "snippets/my_algorithm.cpp",
  "description": "Description of your algorithm"
}
```

### Step 3: Regenerate snippets

```bash
python3 snippet.py
```

Done! Type `cpt-myalgo` in VS Code.

## 🐛 Troubleshooting

### "g++ not found"

**macOS:**
```bash
xcode-select --install
# Or: brew install gcc
```

**Linux:**
```bash
sudo apt install build-essential
```

**Windows:**
```bash
choco install mingw
# Add C:\mingw64\bin to PATH
```

### "bits/stdc++.h not found" (macOS)

Apple Clang doesn't include `bits/stdc++.h`. Use Homebrew GCC:
```bash
brew install gcc
g++-13 -std=c++20 -O2 solution.cpp
```

### Snippets not appearing in VS Code

1. Check snippets were generated:
   ```bash
   ls ~/Library/Application\ Support/Code/User/snippets/cpp.json
   ```
2. Regenerate: `python3 snippet.py`
3. Restart VS Code
4. Ensure file extension is `.cpp`
