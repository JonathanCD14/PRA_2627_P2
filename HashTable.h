#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include "Dict.h"
#include "TableEntry.h"

// std::list is the documented fallback when the Practice 1 ListLinked is unavailable.
template <typename V>
class HashTable : public Dict<V> {
private:
    int n;
    int max;
    std::list<TableEntry<V>>* table;

    int h(const std::string& key) const {
        unsigned long long sum = 0;
        for (unsigned char c : key) sum += c;
        return static_cast<int>(sum % static_cast<unsigned long long>(max));
    }
public:
    explicit HashTable(int size) : n(0), max(size), table(nullptr) {
        if (size <= 0) throw std::invalid_argument("HashTable size must be positive");
        table = new std::list<TableEntry<V>>[max];
    }
    ~HashTable() override { delete[] table; }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    int capacity() const { return max; }
    int entries() override { return n; }
    void insert(std::string key, V value) override {
        auto& bucket = table[h(key)];
        for (const auto& entry : bucket)
            if (entry.key == key) throw std::runtime_error("Key '" + key + "' already exists!");
        bucket.emplace_front(std::move(key), std::move(value));
        ++n;
    }
    V search(std::string key) override {
        for (const auto& entry : table[h(key)]) if (entry.key == key) return entry.value;
        throw std::runtime_error("Key '" + key + "' not found!");
    }
    V remove(std::string key) override {
        auto& bucket = table[h(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                V value = it->value;
                bucket.erase(it);
                --n;
                return value;
            }
        }
        throw std::runtime_error("Key '" + key + "' not found!");
    }
    V operator[](std::string key) { return search(std::move(key)); }

    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& ht) {
        out << "HashTable [entries: " << ht.n << ", capacity: " << ht.max << "]\n==============\n";
        for (int i = 0; i < ht.max; ++i) {
            out << "\n== Cubeta " << i << " ==\n\nList => [\n";
            for (const auto& entry : ht.table[i]) out << "  " << entry << '\n';
            out << "]\n";
        }
        return out << "\n==============\n";
    }
};

#endif
