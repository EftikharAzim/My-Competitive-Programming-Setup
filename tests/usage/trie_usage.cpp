// Trie - Usage Examples
// Common patterns for prefix operations

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool is_end = false;
    int count = 0;
};

struct Trie {
    TrieNode* root;
    
    Trie() {
        root = new TrieNode();
    }
    
    void insert(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children.count(c)) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
        }
        node->is_end = true;
        node->count++;
    }
    
    bool search(const string& word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children.count(c)) {
                return false;
            }
            node = node->children[c];
        }
        return node->is_end;
    }
    
    bool starts_with(const string& prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            if (!node->children.count(c)) {
                return false;
            }
            node = node->children[c];
        }
        return true;
    }
};

int main() {
    // Example 1: Dictionary operations
    cout << "=== Example 1: Dictionary ===\n";
    {
        Trie dict;
        vector<string> words = {"apple", "app", "application", "apply", "banana"};
        
        for (const string& word : words) {
            dict.insert(word);
        }
        
        cout << "Search 'apple': " << (dict.search("apple") ? "Found" : "Not found") << "\n";
        cout << "Search 'app': " << (dict.search("app") ? "Found" : "Not found") << "\n";
        cout << "Search 'appl': " << (dict.search("appl") ? "Found" : "Not found") << "\n";
        cout << "Starts with 'app': " << (dict.starts_with("app") ? "Yes" : "No") << "\n";
        cout << "Starts with 'ban': " << (dict.starts_with("ban") ? "Yes" : "No") << "\n";
    }
    
    // Example 2: Autocomplete
    cout << "\n=== Example 2: Autocomplete ===\n";
    {
        Trie trie;
        vector<string> words = {"cat", "car", "card", "care", "careful", "dog"};
        
        for (const string& word : words) {
            trie.insert(word);
        }
        
        string prefix = "car";
        cout << "Words starting with '" << prefix << "': ";
        
        // Find all words with prefix (DFS)
        function<void(TrieNode*, string)> dfs = [&](TrieNode* node, string current) {
            if (node->is_end) {
                cout << current << " ";
            }
            for (auto& [c, child] : node->children) {
                dfs(child, current + c);
            }
        };
        
        // Navigate to prefix node
        TrieNode* node = trie.root;
        for (char c : prefix) {
            if (!node->children.count(c)) {
                cout << "None\n";
                goto next_example;
            }
            node = node->children[c];
        }
        dfs(node, prefix);
        cout << "\n";
        
        next_example:;
    }
    
    // Example 3: Word frequency
    cout << "\n=== Example 3: Word Frequency ===\n";
    {
        Trie trie;
        vector<string> words = {"hello", "world", "hello", "hello", "world"};
        
        for (const string& word : words) {
            trie.insert(word);
        }
        
        // Count occurrences
        auto count_word = [&](const string& word) {
            TrieNode* node = trie.root;
            for (char c : word) {
                if (!node->children.count(c)) return 0;
                node = node->children[c];
            }
            return node->is_end ? node->count : 0;
        };
        
        cout << "'hello' appears: " << count_word("hello") << " times\n";
        cout << "'world' appears: " << count_word("world") << " times\n";
    }
    
    // Example 4: Longest common prefix
    cout << "\n=== Example 4: Longest Common Prefix ===\n";
    {
        vector<string> words = {"flower", "flow", "flight"};
        
        if (words.empty()) {
            cout << "LCP: \"\"\n";
            return 0;
        }
        
        Trie trie;
        for (const string& word : words) {
            trie.insert(word);
        }
        
        string lcp = "";
        TrieNode* node = trie.root;
        
        while (node->children.size() == 1 && !node->is_end) {
            auto it = node->children.begin();
            lcp += it->first;
            node = it->second;
        }
        
        cout << "Words: ";
        for (const string& w : words) cout << "\"" << w << "\" ";
        cout << "\nLCP: \"" << lcp << "\"\n";
    }
    
    return 0;
}

/*
Time Complexity:
- Insert: O(L) where L = word length
- Search: O(L)
- Starts with: O(L)

Space Complexity: O(ALPHABET_SIZE * L * N) for N words

Common Use Cases:
1. Dictionary/spell checker
2. Autocomplete/search suggestions
3. IP routing (longest prefix matching)
4. Word frequency counting
5. Longest common prefix
6. Pattern matching with wildcards

When to Use:
- Need fast prefix queries
- Autocomplete functionality
- String matching with common prefixes
- Space-efficient storage of strings with common prefixes

LeetCode Problems:
- LC 208: Implement Trie
- LC 211: Design Add and Search Words Data Structure
- LC 212: Word Search II
- LC 14: Longest Common Prefix
- LC 648: Replace Words
*/
