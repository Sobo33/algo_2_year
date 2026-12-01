#include "PlainBst.h"
#include <vector>

void PlainBst::insert(int key) {
    Node* node = root;
    Node* parent = nullptr;
    while (node) {
        parent = node;
        if (key < node->key) node = node->left;
        else if (key > node->key) node = node->right;
        else return;
    }
    Node* added = new Node{key};
    if (!parent) root = added;
    else if (key < parent->key) parent->left = added;
    else parent->right = added;
}

bool PlainBst::search(int key) const {
    const Node* node = root;
    while (node) {
        if (key == node->key) return true;
        if (key < node->key) node = node->left;
        else node = node->right;
    }
    return false;
}

PlainBst::~PlainBst() {
    std::vector<Node*> pending;
    if (root) pending.push_back(root);
    while (!pending.empty()) {
        Node* node = pending.back();
        pending.pop_back();
        if (node->left) pending.push_back(node->left);
        if (node->right) pending.push_back(node->right);
        delete node;
    }
}