#ifndef BSTRE_H
#define BSTRE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
private:
    int nelem;
    BSNode<T> *root;
    
    BSNode<T>* search(BSNode<T>* n, T e) const {
        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }
        if (n->elem == e) {
            return n;
        } else if (e < n->elem) {
            return search(n->left, e);
        } else {
            return search(n->right, e);
        }
    }
    
    BSNode<T>* insert(BSNode<T>* n, T e) {
        if (n == nullptr) {
            nelem++;
            return new BSNode<T>(e);
        }
        if (e == n->elem) {
            throw std::runtime_error("Element already exists!");
        } else if (e < n->elem) {
            n->left = insert(n->left, e);
        } else {
            n->right = insert(n->right, e);
        }
        return n;
    }
    
    void print_inorder(std::ostream &out, BSNode<T>* n) const {
        if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }
    
    BSNode<T>* remove(BSNode<T>* n, T e) {
        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }
        
        if (e < n->elem) {
            n->left = remove(n->left, e);
        } else if (e > n->elem) {
            n->right = remove(n->right, e);
        } else {
            // Nodo encontrado
            if (n->left == nullptr && n->right == nullptr) {
                // Caso 1: Nodo hoja
                delete n;
                nelem--;
                return nullptr;
            } else if (n->left == nullptr) {
                // Caso 2: Solo tiene hijo derecho
                BSNode<T>* temp = n->right;
                delete n;
                nelem--;
                return temp;
            } else if (n->right == nullptr) {
                // Caso 2: Solo tiene hijo izquierdo
                BSNode<T>* temp = n->left;
                delete n;
                nelem--;
                return temp;
            } else {
                // Caso 3: Tiene dos hijos
                BSNode<T>* maxNode = max(n->left);
                n->elem = maxNode->elem;
                n->left = remove_max(n->left);
            }
        }
        return n;
    }
    
    T max(BSNode<T>* n) const {
        if (n == nullptr) {
            throw std::runtime_error("Tree is empty!");
        }
        while (n->right != nullptr) {
            n = n->right;
        }
        return n->elem;
    }
    
    BSNode<T>* max(BSNode<T>* n) {
        if (n == nullptr) {
            throw std::runtime_error("Tree is empty!");
        }
        while (n->right != nullptr) {
            n = n->right;
        }
        return n;
    }
    
    BSNode<T>* remove_max(BSNode<T>* n) {
        if (n == nullptr) {
            throw std::runtime_error("Tree is empty!");
        }
        if (n->right == nullptr) {
            BSNode<T>* left = n->left;
            delete n;
            nelem--;
            return left;
        }
        n->right = remove_max(n->right);
        return n;
    }
    
    void delete_cascade(BSNode<T>* n) {
        if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    BSTree() : nelem(0), root(nullptr) {}
    
    int size() const {
        return nelem;
    }
    
    T search(T e) const {
        return search(root, e)->elem;
    }
    
    T operator[](T e) const {
        return search(root, e)->elem;
    }
    
    void insert(T e) {
        root = insert(root, e);
    }
    
    friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }
    
    void remove(T e) {
        root = remove(root, e);
    }
    
    ~BSTree() {
        delete_cascade(root);
    }
};

#endif
