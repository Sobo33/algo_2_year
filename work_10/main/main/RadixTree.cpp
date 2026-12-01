#include "RadixTree.h"
#include <iostream>
#include <utility>

using namespace std;

static int childIndex(const RadixNode& node, char first) {
    for (int i = 0; i < static_cast<int>(node.children.size()); ++i) {
        if (node.children[i].edge[0] == first) return i;
    }
    return -1;
}

static size_t commonLength(const string& edge, const string& word, size_t start) {
    size_t count = 0;
    while (count < edge.size() && start + count < word.size()
           && edge[count] == word[start + count]) ++count;
    return count;
}

void RadixTree::insert(const string& word) {
    RadixNode* node = &root;
    size_t pos = 0;
    while (pos < word.size()) {
        int index = childIndex(*node, word[pos]);
        if (index == -1) {
            node->children.push_back({word.substr(pos), true, {}});
            return;
        }

        RadixNode& child = node->children[index];
        size_t shared = commonLength(child.edge, word, pos);
        pos += shared;
        if (shared == child.edge.size()) {
            node = &child;
            continue;
        }

        RadixNode oldChild = move(child);
        child = {oldChild.edge.substr(0, shared), pos == word.size(), {}};
        oldChild.edge.erase(0, shared);
        child.children.push_back(move(oldChild));
        if (pos < word.size()) child.children.push_back({word.substr(pos), true, {}});
        return;
    }
    node->wordEnd = true;
}

static const RadixNode* locate(const RadixNode& root, const string& text, size_t& used) {
    const RadixNode* node = &root;
    size_t pos = 0;
    used = 0;
    while (pos < text.size()) {
        int index = childIndex(*node, text[pos]);
        if (index == -1) return nullptr;
        node = &node->children[index];
        used = commonLength(node->edge, text, pos);
        pos += used;
        if (used < node->edge.size() && pos < text.size()) return nullptr;
    }
    return node;
}

bool RadixTree::search(const string& word) const {
    size_t used;
    const RadixNode* node = locate(root, word, used);
    return node && used == node->edge.size() && node->wordEnd;
}

static void collect(const RadixNode& node, string& word, vector<string>& result) {
    if (node.wordEnd) result.push_back(word);
    for (const RadixNode& child : node.children) {
        size_t oldSize = word.size();
        word += child.edge;
        collect(child, word, result);
        word.resize(oldSize);
    }
}

vector<string> RadixTree::withPrefix(const string& prefix) const {
    vector<string> result;
    size_t used;
    const RadixNode* node = locate(root, prefix, used);
    if (node) {
        string word = prefix + node->edge.substr(used);
        collect(*node, word, result);
    }
    return result;
}

static void printEdges(const RadixNode& node, int depth) {
    for (const RadixNode& child : node.children) {
        cout << string(depth * 2, ' ') << child.edge;
        if (child.wordEnd) cout << " *";
        cout << '\n';
        printEdges(child, depth + 1);
    }
}

void RadixTree::print() const {
    printEdges(root, 0);
}
