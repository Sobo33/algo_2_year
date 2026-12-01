#pragma once

class PlainBst {
    struct Node {
        int key;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    Node* root = nullptr;

public:
    PlainBst() = default;
    ~PlainBst();
    PlainBst(const PlainBst&) = delete;
    PlainBst& operator=(const PlainBst&) = delete;

    void insert(int key);
    bool search(int key) const;
};
