#include <iostream>
#include "BSTree.h"

int main() {
    BSTree<int> tree;
    for (int value : {15, 7, 3, 11, 9, 18, 21, 20}) tree.insert(value);
    std::cout << "BSTree<int> size=" << tree.size() << "\n" << tree << '\n';
    for (int value : {9, 11, 7, 15}) { tree.remove(value); std::cout << "remove " << value << ": " << tree << '\n'; }
}
