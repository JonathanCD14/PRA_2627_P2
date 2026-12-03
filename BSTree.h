#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
private:
    int nelem;
    BSNode<T>* root;

    BSNode<T>* search(BSNode<T>* n, const T& e) const {
        if (!n) throw std::runtime_error("Element not found!");
        if (e < n->elem) return search(n->left, e);
        if (e > n->elem) return search(n->right, e);
        return n;
    }
    BSNode<T>* insert(BSNode<T>* n, const T& e) {
        if (!n) { ++nelem; return new BSNode<T>(e); }
        if (e < n->elem) n->left = insert(n->left, e);
        else if (e > n->elem) n->right = insert(n->right, e);
        else throw std::runtime_error("Duplicated element!");
        return n;
    }
    void print_inorder(std::ostream& out, BSNode<T>* n) const {
        if (!n) return;
        print_inorder(out, n->left);
        out << n->elem << ' ';
        print_inorder(out, n->right);
    }
    T max(BSNode<T>* n) const {
        if (!n) throw std::runtime_error("Element not found!");
        return n->right ? max(n->right) : n->elem;
    }
    BSNode<T>* remove_max(BSNode<T>* n) {
        if (!n->right) { BSNode<T>* left = n->left; delete n; return left; }
        n->right = remove_max(n->right);
        return n;
    }
    BSNode<T>* remove(BSNode<T>* n, const T& e) {
        if (!n) throw std::runtime_error("Element not found!");
        if (e < n->elem) n->left = remove(n->left, e);
        else if (e > n->elem) n->right = remove(n->right, e);
        else {
            --nelem;
            if (n->left && n->right) {
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            } else {
                BSNode<T>* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
        }
        return n;
    }
    void delete_cascade(BSNode<T>* n) {
        if (!n) return;
        delete_cascade(n->left);
        delete_cascade(n->right);
        delete n;
    }

public:
    BSTree() : nelem(0), root(nullptr) {}
    ~BSTree() { delete_cascade(root); }
    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;

    int size() const { return nelem; }
    T search(T e) const { return search(root, e)->elem; }
    T operator[](T e) const { return search(e); }
    void insert(T e) { root = insert(root, e); }
    void remove(T e) { root = remove(root, e); }

    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& tree) {
        tree.print_inorder(out, tree.root);
        return out;
    }
};

#endif
