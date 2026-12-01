#pragma once

struct AvlNode {
    int key;
    int height = 1;
    AvlNode* left = nullptr;
    AvlNode* right = nullptr;
};

class AvlTree {
    AvlNode* root = nullptr;

public:
    AvlTree() = default;
    ~AvlTree();
    AvlTree(const AvlTree&) = delete;
    AvlTree& operator=(const AvlTree&) = delete;

    void insert(int key);
    bool search(int key) const;
    void remove(int key);
    void merge(const AvlTree& other);
    void print() const;
};