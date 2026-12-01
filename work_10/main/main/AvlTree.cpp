#include "AvlTree.h"
#include <algorithm>
#include <iostream>
#include <string>

static int height(const AvlNode* node) {
    return node ? node->height : 0;
}

static void updateHeight(AvlNode* node) {
    node->height = 1 + std::max(height(node->left), height(node->right));
}

static int balanceFactor(const AvlNode* node) {
    return height(node->left) - height(node->right);
}

static AvlNode* rotateRight(AvlNode* top) {
    AvlNode* next = top->left;
    top->left = next->right;
    next->right = top;
    updateHeight(top);
    updateHeight(next);
    return next;
}

static AvlNode* rotateLeft(AvlNode* top) {
    AvlNode* next = top->right;
    top->right = next->left;
    next->left = top;
    updateHeight(top);
    updateHeight(next);
    return next;
}

static AvlNode* balance(AvlNode* node) {
    updateHeight(node);
    if (balanceFactor(node) > 1) {
        if (balanceFactor(node->left) < 0) node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balanceFactor(node) < -1) {
        if (balanceFactor(node->right) > 0) node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

static AvlNode* insertNode(AvlNode* node, int key) {
    if (!node) return new AvlNode{key};
    if (key < node->key) node->left = insertNode(node->left, key);
    else if (key > node->key) node->right = insertNode(node->right, key);
    else return node;
    return balance(node);
}

static AvlNode* removeNode(AvlNode* node, int key) {
    if (!node) return nullptr;
    if (key < node->key) node->left = removeNode(node->left, key);
    else if (key > node->key) node->right = removeNode(node->right, key);
    else {
        if (!node->left || !node->right) {
            AvlNode* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        AvlNode* smallest = node->right;
        while (smallest->left) smallest = smallest->left;
        node->key = smallest->key;
        node->right = removeNode(node->right, smallest->key);
    }
    return balance(node);
}

void AvlTree::insert(int key) {
    root = insertNode(root, key);
}

void AvlTree::remove(int key) {
    root = removeNode(root, key);
}

bool AvlTree::search(int key) const {
    const AvlNode* node = root;
    while (node) {
        if (key == node->key) return true;
        if (key < node->key) node = node->left;
        else node = node->right;
    }
    return false;
}

static void addSubtree(AvlTree& tree, const AvlNode* node) {
    if (!node) return;
    tree.insert(node->key);
    addSubtree(tree, node->left);
    addSubtree(tree, node->right);
}

void AvlTree::merge(const AvlTree& other) {
    if (this != &other) addSubtree(*this, other.root);
}

static void destroy(AvlNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

AvlTree::~AvlTree() {
    destroy(root);
}

static void printNode(const AvlNode* node, int depth) {
    if (!node) return;
    printNode(node->right, depth + 1);
    std::cout << std::string(depth * 4, ' ') << node->key << " (h=" << node->height << ")\n";
    printNode(node->left, depth + 1);
}

void AvlTree::print() const {
    printNode(root, 0);
}