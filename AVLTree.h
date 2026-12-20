#ifndef AVLTREE_H
#define AVLTREE_H

#include "LinkedList.h"

template<typename T>
class TreeNode {
public:
    T element;
    TreeNode<T>* left;
    TreeNode<T>* right;
    int height;

    TreeNode(const T& element) {
        this->element = element;
        left = nullptr;
        right = nullptr;
        height = 0;
    }
};

template<typename T>
class BST {
protected:
    TreeNode<T>* root;
    int size;

    int getHeight(TreeNode<T>* node) const {
        if (node == nullptr) {
            return -1;
        }
        return node->height;
    }

    void updateHeight(TreeNode<T>* node) {
        int leftH = getHeight(node->left);
        int rightH = getHeight(node->right);
        node->height = 1 + (leftH > rightH ? leftH : rightH);
    }

    TreeNode<T>* minNode(TreeNode<T>* node) const {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    void clear(TreeNode<T>* node) {
        if (node == nullptr) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    void collectInorder(TreeNode<T>* node, LinkedList<T>& list) const {
        if (node == nullptr) {
            return;
        }
        collectInorder(node->left, list);
        list.addLast(node->element);
        collectInorder(node->right, list);
    }

    virtual TreeNode<T>* insertNode(TreeNode<T>* node, const T& value, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new TreeNode<T>(value);
        }
        if (value < node->element) {
            node->left = insertNode(node->left, value, inserted);
        } else if (value > node->element) {
            node->right = insertNode(node->right, value, inserted);
        }
        return node;
    }

    virtual TreeNode<T>* removeNode(TreeNode<T>* node, const T& value, bool& removed) {
        if (node == nullptr) {
            return nullptr;
        }
        if (value < node->element) {
            node->left = removeNode(node->left, value, removed);
        } else if (value > node->element) {
            node->right = removeNode(node->right, value, removed);
        } else {
            removed = true;
            if (node->left == nullptr) {
                TreeNode<T>* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                TreeNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode<T>* succ = minNode(node->right);
            node->element = succ->element;
            bool ignored = false;
            node->right = removeNode(node->right, succ->element, ignored);
        }
        return node;
    }

public:
    BST() {
        root = nullptr;
        size = 0;
    }

    virtual ~BST() {
        clear();
    }

    T* search(const T& element) const {
        TreeNode<T>* cur = root;
        while (cur != nullptr) {
            if (element < cur->element) {
                cur = cur->left;
            } else if (element > cur->element) {
                cur = cur->right;
            } else {
                return &(cur->element);
            }
        }
        return nullptr;
    }

    bool insert(const T& element) {
        bool inserted = false;
        root = insertNode(root, element, inserted);
        if (inserted) {
            size++;
        }
        return inserted;
    }

    bool remove(const T& element) {
        bool removed = false;
        root = removeNode(root, element, removed);
        if (removed) {
            size--;
        }
        return removed;
    }

    void inorder(LinkedList<T>& list) const {
        collectInorder(root, list);
    }

    void clear() {
        clear(root);
        root = nullptr;
        size = 0;
    }

    int getSize() const {
        return size;
    }
};

template<typename T>
class AVLTree : public BST<T> {
private:
    int getBalanceFactor(TreeNode<T>* node) const {
        if (node == nullptr) {
            return 0;
        }
        return this->getHeight(node->right) - this->getHeight(node->left);
    }

    TreeNode<T>* rotateRight(TreeNode<T>* y) {
        TreeNode<T>* x = y->left;
        TreeNode<T>* T2 = x->right;
        x->right = y;
        y->left = T2;
        this->updateHeight(y);
        this->updateHeight(x);
        return x;
    }

    TreeNode<T>* rotateLeft(TreeNode<T>* x) {
        TreeNode<T>* y = x->right;
        TreeNode<T>* T2 = y->left;
        y->left = x;
        x->right = T2;
        this->updateHeight(x);
        this->updateHeight(y);
        return y;
    }

    TreeNode<T>* balance(TreeNode<T>* node) {
        if (node == nullptr) {
            return node;
        }
        this->updateHeight(node);
        int bf = getBalanceFactor(node);

        if (bf < -1 && getBalanceFactor(node->left) <= 0) {
            return rotateRight(node);
        }
        if (bf < -1 && getBalanceFactor(node->left) > 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf > 1 && getBalanceFactor(node->right) >= 0) {
            return rotateLeft(node);
        }
        if (bf > 1 && getBalanceFactor(node->right) < 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    TreeNode<T>* insertNode(TreeNode<T>* node, const T& value, bool& inserted) {
        node = BST<T>::insertNode(node, value, inserted);
        return balance(node);
    }

    TreeNode<T>* removeNode(TreeNode<T>* node, const T& value, bool& removed) {
        node = BST<T>::removeNode(node, value, removed);
        return balance(node);
    }

public:
    AVLTree() : BST<T>() {}
};

#endif
