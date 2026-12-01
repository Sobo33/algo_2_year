#include "BinaryTree.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <string>

using namespace std;

static void destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

BinaryTree::~BinaryTree() {
    destroy(root);
}

static void visitPre(const Node* node, vector<int>& result) {
    if (!node) return;
    result.push_back(node->key);
    visitPre(node->left, result);
    visitPre(node->right, result);
}

static void visitIn(const Node* node, vector<int>& result) {
    if (!node) return;
    visitIn(node->left, result);
    result.push_back(node->key);
    visitIn(node->right, result);
}

static void visitPost(const Node* node, vector<int>& result) {
    if (!node) return;
    visitPost(node->left, result);
    visitPost(node->right, result);
    result.push_back(node->key);
}

vector<int> BinaryTree::preOrder() const {
    vector<int> result;
    visitPre(root, result);
    return result;
}

vector<int> BinaryTree::inOrder() const {
    vector<int> result;
    visitIn(root, result);
    return result;
}

vector<int> BinaryTree::postOrder() const {
    vector<int> result;
    visitPost(root, result);
    return result;
}

vector<int> BinaryTree::levelOrder() const {
    vector<int> result;
    if (!root) return result;
    queue<const Node*> pending;
    pending.push(root);
    while (!pending.empty()) {
        const Node* node = pending.front();
        pending.pop();
        result.push_back(node->key);
        if (node->left) pending.push(node->left);
        if (node->right) pending.push(node->right);
    }
    return result;
}

long long BinaryTree::maxLevelSum() const {
    if (!root) return 0;
    long long best = root->key;
    queue<const Node*> pending;
    pending.push(root);
    while (!pending.empty()) {
        int count = static_cast<int>(pending.size());
        long long sum = 0;
        for (int i = 0; i < count; ++i) {
            const Node* node = pending.front();
            pending.pop();
            sum += node->key;
            if (node->left) pending.push(node->left);
            if (node->right) pending.push(node->right);
        }
        best = max(best, sum);
    }
    return best;
}

static int nodeHeight(const Node* node) {
    if (!node) return 0;
    return 1 + max(nodeHeight(node->left), nodeHeight(node->right));
}

int BinaryTree::height() const {
    return nodeHeight(root);
}

static void printNode(const Node* node, int depth) {
    if (!node) return;
    printNode(node->right, depth + 1);
    cout << string(depth * 4, ' ') << node->key << '\n';
    printNode(node->left, depth + 1);
}

void BinaryTree::print() const {
    printNode(root, 0);
}
