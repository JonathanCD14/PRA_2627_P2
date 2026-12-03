#include <iostream>
#include <utility>
#include "BSTreeDict.h"

int main() {
    BSTreeDict<int> dict;
    for (const auto& item : {std::pair<const char*, int>{"c",3}, {"f",6}, {"a",1}, {"b",2}, {"d",4}, {"e",5}})
        dict.insert(item.first, item.second);
    std::cout << "entries: " << dict.entries() << "\n" << dict << '\n'
              << "search('a'): " << dict.search("a") << "\noperator[]('d'): " << dict["d"]
              << "\nremove('c'): " << dict.remove("c") << "\n" << dict << '\n';
    try { dict.insert("a", 1); } catch (const std::runtime_error& e) { std::cout << e.what() << '\n'; }
    try { dict.search("j"); } catch (const std::runtime_error& e) { std::cout << e.what() << '\n'; }
    try { dict.remove("c"); } catch (const std::runtime_error& e) { std::cout << e.what() << '\n'; }
}
