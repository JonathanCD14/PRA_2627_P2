#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {
private:
    BSTree<TableEntry<V>>* tree;
public:
    BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}
    ~BSTreeDict() override { delete tree; }
    BSTreeDict(const BSTreeDict&) = delete;
    BSTreeDict& operator=(const BSTreeDict&) = delete;

    void insert(std::string key, V value) override {
        try { tree->insert(TableEntry<V>(std::move(key), std::move(value))); }
        catch (const std::runtime_error&) {
            throw std::runtime_error("Duplicated element!");
        }
    }
    V search(std::string key) override {
        try { return tree->search(TableEntry<V>(std::move(key))).value; }
        catch (const std::runtime_error&) { throw std::runtime_error("Element not found!"); }
    }
    V remove(std::string key) override {
        try {
            TableEntry<V> entry = tree->search(TableEntry<V>(key));
            tree->remove(entry);
            return entry.value;
        } catch (const std::runtime_error&) { throw std::runtime_error("Element not found!"); }
    }
    int entries() override { return tree->size(); }
    V operator[](std::string key) { return search(std::move(key)); }

    friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V>& dict) {
        return out << *dict.tree;
    }
};

#endif
