#include "HashTable.h"

int HashTable::capacity() const {
    return static_cast<int>(buckets.size());
}

int HashTable::bucketIndex(int key, int capacity) {
    int index = key % capacity;
    if (index < 0) index += capacity;
    return index;
}

void HashTable::expand() {
    int newCapacity = capacity() * 2;
    std::vector<std::list<Entry>> larger(newCapacity);
    for (const auto& chain : buckets) {
        for (const Entry& entry : chain) {
            larger[bucketIndex(entry.key, newCapacity)].push_back(entry);
        }
    }
    buckets.swap(larger);
}

void HashTable::insert(int key, int value) {
    for (Entry& entry : buckets[bucketIndex(key, capacity())]) {
        if (entry.key == key) {
            entry.value = value;
            return;
        }
    }
    if (count + 1 > capacity() * 0.75) expand();
    buckets[bucketIndex(key, capacity())].push_back({key, value});
    ++count;
}

bool HashTable::find(int key, int& value) const {
    for (const Entry& entry : buckets[bucketIndex(key, capacity())]) {
        if (entry.key == key) {
            value = entry.value;
            return true;
        }
    }
    return false;
}

bool HashTable::remove(int key) {
    auto& chain = buckets[bucketIndex(key, capacity())];
    for (auto it = chain.begin(); it != chain.end(); ++it) {
        if (it->key == key) {
            chain.erase(it);
            --count;
            return true;
        }
    }
    return false;
}