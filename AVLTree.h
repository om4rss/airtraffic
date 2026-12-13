#ifndef AVLTREE_H
#define AVLTREE_H

// Explaining for my team 2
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

    virtual TreeNode<T>* createNewNode(const T& element) {
        return new TreeNode<T>(element);
    }

    void clear(TreeNode<T>* node) {
        if (node == nullptr) {
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    void copyTree(TreeNode<T>* node) {
        if (node == nullptr) {
            return;
        }
        insert(node->element);
        copyTree(node->left);
        copyTree(node->right);
    }

    void collectInorder(TreeNode<T>* node, LinkedList<T>& list) const {
        if (node == nullptr) {
            return;
        }
        collectInorder(node->left, list);
        list.addLast(node->element);
        collectInorder(node->right, list);
    }

public:
    BST() {
        root = nullptr;
        size = 0;
    }

    BST(const BST<T>& tree) {
        root = nullptr;
        size = 0;
        copyTree(tree.root);
    }

    virtual ~BST() {
        clear();
    }

    bool search(const T& element) const {
        TreeNode<T>* current = root;
        while (current != nullptr) {
            if (element < current->element) {
                current = current->left;
            } else if (element > current->element) {
                current = current->right;
            } else {
                return true;
            }
        }
        return false;
    }

    T* find(const T& element) const {
        TreeNode<T>* current = root;
        while (current != nullptr) {
            if (element < current->element) {
                current = current->left;
            } else if (element > current->element) {
                current = current->right;
            } else {
                return &(current->element);
            }
        }
        return nullptr;
    }

    virtual bool insert(const T& element) {
        if (root == nullptr) {
            root = createNewNode(element);
        } else {
            TreeNode<T>* parent = nullptr;
            TreeNode<T>* current = root;
            while (current != nullptr) {
                if (element < current->element) {
                    parent = current;
                    current = current->left;
                } else if (element > current->element) {
                    parent = current;
                    current = current->right;
                } else {
                    return false;
                }
            }
            if (element < parent->element) {
                parent->left = createNewNode(element);
            } else {
                parent->right = createNewNode(element);
            }
        }
        size++;
        return true;
    }

    virtual bool remove(const T& element) {
        TreeNode<T>* parent = nullptr;
        TreeNode<T>* current = root;
        while (current != nullptr) {
            if (element < current->element) {
                parent = current;
                current = current->left;
            } else if (element > current->element) {
                parent = current;
                current = current->right;
            } else {
                break;
            }
        }
        if (current == nullptr) {
            return false;
        }
        if (current->left == nullptr) {
            if (parent == nullptr) {
                root = current->right;
            } else if (element < parent->element) {
                parent->left = current->right;
            } else {
                parent->right = current->right;
            }
            delete current;
        } else {
            TreeNode<T>* parentOfRightMost = current;
            TreeNode<T>* rightMost = current->left;
            while (rightMost->right != nullptr) {
                parentOfRightMost = rightMost;
                rightMost = rightMost->right;
            }
            current->element = rightMost->element;
            if (parentOfRightMost->right == rightMost) {
                parentOfRightMost->right = rightMost->left;
            } else {
                parentOfRightMost->left = rightMost->left;
            }
            delete rightMost;
        }
        size--;
        return true;
    }

    int getSize() const {
        return size;
    }

    void clear() {
        clear(root);
        root = nullptr;
        size = 0;
    }

    void toInorderList(LinkedList<T>& list) const {
        collectInorder(root, list);
    }
};

template<typename T>
class AVLTree : public BST<T> {
private:
    int getHeight(TreeNode<T>* node) const {
        return (node == nullptr) ? -1 : node->height;
    }

    void updateHeight(TreeNode<T>* node) {
        if (node == nullptr) {
            return;
        }
        int leftH = getHeight(node->left);
        int rightH = getHeight(node->right);
        node->height = 1 + (leftH > rightH ? leftH : rightH);
    }

    int balanceFactor(TreeNode<T>* node) const {
        if (node == nullptr) {
            return 0;
        }
        return getHeight(node->right) - getHeight(node->left);
    }

    void balanceLL(TreeNode<T>* A, TreeNode<T>* parentOfA) {
        TreeNode<T>* B = A->left;
        if (A == this->root) {
            this->root = B;
        } else if (parentOfA->left == A) {
            parentOfA->left = B;
        } else {
            parentOfA->right = B;
        }
        A->left = B->right;
        B->right = A;
        updateHeight(A);
        updateHeight(B);
    }

    void balanceRR(TreeNode<T>* A, TreeNode<T>* parentOfA) {
        TreeNode<T>* B = A->right;
        if (A == this->root) {
            this->root = B;
        } else if (parentOfA->left == A) {
            parentOfA->left = B;
        } else {
            parentOfA->right = B;
        }
        A->right = B->left;
        B->left = A;
        updateHeight(A);
        updateHeight(B);
    }

    void balanceLR(TreeNode<T>* A, TreeNode<T>* parentOfA) {
        TreeNode<T>* B = A->left;
        TreeNode<T>* C = B->right;
        if (A == this->root) {
            this->root = C;
        } else if (parentOfA->left == A) {
            parentOfA->left = C;
        } else {
            parentOfA->right = C;
        }
        A->left = C->right;
        B->right = C->left;
        C->left = B;
        C->right = A;
        updateHeight(A);
        updateHeight(B);
        updateHeight(C);
    }

    void balanceRL(TreeNode<T>* A, TreeNode<T>* parentOfA) {
        TreeNode<T>* B = A->right;
        TreeNode<T>* C = B->left;
        if (A == this->root) {
            this->root = C;
        } else if (parentOfA->left == A) {
            parentOfA->left = C;
        } else {
            parentOfA->right = C;
        }
        A->right = C->left;
        B->left = C->right;
        C->left = A;
        C->right = B;
        updateHeight(A);
        updateHeight(B);
        updateHeight(C);
    }

    void balancePath(const T& element) {
        TreeNode<T>* path[128];
        int pathLen = 0;
        TreeNode<T>* current = this->root;
        while (current != nullptr && pathLen < 128) {
            path[pathLen++] = current;
            if (element < current->element) {
                current = current->left;
            } else if (element > current->element) {
                current = current->right;
            } else {
                break;
            }
        }

        for (int i = pathLen - 1; i >= 0; i--) {
            TreeNode<T>* A = path[i];
            updateHeight(A);
            TreeNode<T>* parentOfA = (i == 0) ? nullptr : path[i - 1];
            int bf = balanceFactor(A);

            if (bf == -2) {
                if (balanceFactor(A->left) <= 0) {
                    balanceLL(A, parentOfA);
                } else {
                    balanceLR(A, parentOfA);
                }
            } else if (bf == 2) {
                if (balanceFactor(A->right) >= 0) {
                    balanceRR(A, parentOfA);
                } else {
                    balanceRL(A, parentOfA);
                }
            }
        }
    }

public:
    AVLTree() : BST<T>() {}

    bool insert(const T& element) override {
        bool successful = BST<T>::insert(element);
        if (!successful) {
            return false;
        }
        balancePath(element);
        return true;
    }

    bool remove(const T& element) override {
        if (this->root == nullptr) {
            return false;
        }
        TreeNode<T>* parent = nullptr;
        TreeNode<T>* current = this->root;
        while (current != nullptr) {
            if (element < current->element) {
                parent = current;
                current = current->left;
            } else if (element > current->element) {
                parent = current;
                current = current->right;
            } else {
                break;
            }
        }
        if (current == nullptr) {
            return false;
        }

        T balanceKey = element;
        if (current->left == nullptr) {
            if (parent == nullptr) {
                this->root = current->right;
            } else if (element < parent->element) {
                parent->left = current->right;
            } else {
                parent->right = current->right;
            }
            if (parent != nullptr) {
                balanceKey = parent->element;
            }
            delete current;
            this->size--;
            if (this->root != nullptr) {
                balancePath(balanceKey);
            }
        } else {
            TreeNode<T>* parentOfRightMost = current;
            TreeNode<T>* rightMost = current->left;
            while (rightMost->right != nullptr) {
                parentOfRightMost = rightMost;
                rightMost = rightMost->right;
            }
            current->element = rightMost->element;
            balanceKey = parentOfRightMost->element;
            if (parentOfRightMost->right == rightMost) {
                parentOfRightMost->right = rightMost->left;
            } else {
                parentOfRightMost->left = rightMost->left;
            }
            delete rightMost;
            this->size--;
            balancePath(balanceKey);
        }
        return true;
    }
};

#endif
