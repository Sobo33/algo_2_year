#include "SearchTree.h"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>

using namespace std;

void printValues(const char* label, const vector<int>& values) {
    cout << label;
    for (int key : values) cout << ' ' << key;
    cout << '\n';
}

int main() {
    Node* root = new Node{4};
    root->left = new Node{7, new Node{3}, new Node{-2}};
    root->right = new Node{-1, new Node{9}, new Node{5}};
    BinaryTree tree(root);
    cout << "Binary tree (right branches above the root):\n";
    tree.print();
    printValues("Pre-order:", tree.preOrder());
    printValues("In-order:", tree.inOrder());
    printValues("Post-order:", tree.postOrder());
    printValues("Level-order:", tree.levelOrder());
    cout << "Maximum level sum: " << tree.maxLevelSum() << '\n';

    vector<int> keys(99);
    iota(keys.begin(), keys.end(), 1);
    mt19937 generator(13);
    shuffle(keys.begin(), keys.end(), generator);
    keys.resize(20);
    SearchTree bst;
    for (int key : keys) bst.insert(key);
    printValues("\nBST input:", keys);
    printValues("BST in-order:", bst.inOrder());
    cout << "Minimum: " << bst.minimum()->key << ", maximum: " << bst.maximum()->key
         << ", height: " << bst.height() << "\nSum in [20, 60]: " << bst.rangeSum(20, 60) << '\n';

    cout << "Enter a key to remove: ";
    int key;
    if (!(cin >> key)) return 0;
    if (bst.search(key)) {
        bst.remove(key);
        cout << "Removed " << key << '\n';
    } else {
        cout << "Key not found\n";
    }
    printValues("BST in-order after removal:", bst.inOrder());
    bst.print();
}
