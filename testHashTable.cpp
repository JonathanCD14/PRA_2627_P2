#include <iostream>
#include <utility>
#include "HashTable.h"

int main() {
    HashTable<int> dict(3);
    std::cout << dict << "\ndict.capacity(): " << dict.capacity() << "\ndict.entries(): " << dict.entries() << '\n';
    for (const auto& item : {std::pair<const char*, int>{"One",1}, {"Two",2}, {"Three",3}, {"Four",4}, {"Five",5}, {"Six",6}})
        dict.insert(item.first, item.second);
    std::cout << '\n' << dict << "dict.search('One'): " << dict.search("One")
              << "\ndict['Four']: " << dict["Four"] << "\ndict.remove('Three'): " << dict.remove("Three") << "\n\n" << dict;
    try { dict.insert("One", 1); } catch (const std::runtime_error& e) { std::cout << "dict.insert('One') => throwed std::runtime_error: " << e.what() << '\n'; }
    try { dict.search("Ten"); } catch (const std::runtime_error& e) { std::cout << "dict.search('Ten') => throwed std::runtime_error: " << e.what() << '\n'; }
    try { dict.remove("Ten"); } catch (const std::runtime_error& e) { std::cout << "dict.remove('Ten') => throwed std::runtime_error: " << e.what() << '\n'; }
}
