#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <ostream>
#include <string>

template <typename V>
class TableEntry {
public:
    std::string key;
    V value;

    TableEntry() : key(), value() {}
    explicit TableEntry(std::string key) : key(key), value() {}
    TableEntry(std::string key, V value) : key(key), value(value) {}

    friend bool operator==(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key == b.key;
    }
    friend bool operator!=(const TableEntry<V>& a, const TableEntry<V>& b) {
        return !(a == b);
    }
    friend bool operator<(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key < b.key;
    }
    friend bool operator>(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key > b.key;
    }
    friend std::ostream& operator<<(std::ostream& out, const TableEntry<V>& entry) {
        return out << "('" << entry.key << "' => " << entry.value << ')';
    }
};

#endif
