#include "SearchTree.h"

static Node* insertNode(Node* node, int key) {
    if (!node) return new Node{key};
    if (key < node->key) node->left = insertNode(node->left, key);
    if (key > node->key) node->right = insertNode(node->right, key);
    return node;
}

void SearchTree::insert(int key) {
    root = insertNode(root, key);
}

bool SearchTree::search(int key) const {
    const Node* node = root;
    while (node) {
        if (key == node->key) return true;
        if (key < node->key) node = node->left;
        else node = node->right;
    }
    return false;
}

static const Node* leftmost(const Node* node) {
    while (node && node->left) node = node->left;
    return node;
}

const Node* SearchTree::minimum() const {
    return leftmost(root);
}

const Node* SearchTree::maximum() const {
    const Node* node = root;
    while (node && node->right) node = node->right;
    return node;
}

static Node* removeNode(Node* node, int key) {
    if (!node) return nullptr;
    if (key < node->key) node->left = removeNode(node->left, key);
    else if (key > node->key) node->right = removeNode(node->right, key);
    else {
        if (!node->left || !node->right) {
            Node* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        node->key = leftmost(node->right)->key;
        node->right = removeNode(node->right, node->key);
    }
    return node;
}

void SearchTree::remove(int key) {
    root = removeNode(root, key);
}

static long long sumInRange(const Node* node, int low, int high) {
    if (!node) return 0;
    if (node->key < low) return sumInRange(node->right, low, high);
    if (node->key > high) return sumInRange(node->left, low, high);
    return node->key + sumInRange(node->left, low, high) + sumInRange(node->right, low, high);
}

long long SearchTree::rangeSum(int low, int high) const {
    if (low > high) return 0;
    return sumInRange(root, low, high);
}
