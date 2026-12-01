#pragma once
#include <list>
#include <vector>

class HashTable {
    struct Entry {
        int key;
        int value;
    };
    std::vector<std::list<Entry>> buckets{4};
    int count = 0;

    static int bucketIndex(int key, int capacity);
    void expand();

public:
    void insert(int key, int value);
    bool find(int key, int& value) const;
    bool remove(int key);
    int capacity() const;
};