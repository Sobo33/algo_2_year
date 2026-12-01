#pragma once
#include "BinaryTree.h"

class SearchTree : public BinaryTree {
public:
    void insert(int key);
    bool search(int key) const;
    void remove(int key);
    const Node* minimum() const;
    const Node* maximum() const;
    long long rangeSum(int low, int high) const;
};
