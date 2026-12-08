// Trie (Prefix Tree) - Efficient string prefix operations
// Time: O(L) insert/search where L = string length
// Space: O(ALPHABET_SIZE * L * N) for N strings

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool is_end = false;
    int count = 0; // Number of words ending here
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
    
    void erase(const string& word) {
        erase_helper(root, word, 0);
    }
    
    bool erase_helper(TrieNode* node, const string& word, int depth) {
        if (!node) return false;
        
        if (depth == (int)word.size()) {
            if (node->is_end) {
                node->count--;
                if (node->count == 0) {
                    node->is_end = false;
                }
            }
            return node->children.empty() && !node->is_end;
        }
        
        char c = word[depth];
        if (!node->children.count(c)) {
            return false;
        }
        
        bool should_delete = erase_helper(node->children[c], word, depth + 1);
        
        if (should_delete) {
            delete node->children[c];
            node->children.erase(c);
            return node->children.empty() && !node->is_end;
        }
        
        return false;
    }
};
