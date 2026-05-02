#ifndef RBTREE_H
#define RBTREE_H

#include <iostream>

template<typename Key, typename Value>
class RBTree {
private:
    enum Color { RED, BLACK };

    struct Node {
        Key key;
        Value value;
        Color color;
        Node* left;
        Node* right;
        Node* parent;

        Node(Key k, Value v) : key(k), value(v), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;
    Node* nil; // sentinel node

    void leftRotate(Node* x);
    void rightRotate(Node* x);
    void insertFixup(Node* z);
    void deleteFixup(Node* x);
    void transplant(Node* u, Node* v);
    Node* minimum(Node* x);
    void inorderHelper(Node* node);
    void destroyTree(Node* node);

public:
    RBTree();
    ~RBTree();
    void insert(Key key, Value value);
    bool search(Key key, Value& value);
    void remove(Key key);
    void inorder();
};

template<typename Key, typename Value>
RBTree<Key, Value>::RBTree() {
    nil = new Node(Key(), Value());
    nil->color = BLACK;
    root = nil;
}

template<typename Key, typename Value>
RBTree<Key, Value>::~RBTree() {
    destroyTree(root);
    delete nil;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::destroyTree(Node* node) {
    if (node != nil) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

template<typename Key, typename Value>
void RBTree<Key, Value>::leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    if (y->left != nil) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == nil) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    if (y->right != nil) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == nil) root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::insert(Key key, Value value) {
    Node* z = new Node(key, value);
    Node* y = nil;
    Node* x = root;
    while (x != nil) {
        y = x;
        if (z->key < x->key) x = x->left;
        else x = x->right;
    }
    z->parent = y;
    if (y == nil) root = z;
    else if (z->key < y->key) y->left = z;
    else y->right = z;
    z->left = nil;
    z->right = nil;
    z->color = RED;
    insertFixup(z);
}

template<typename Key, typename Value>
void RBTree<Key, Value>::insertFixup(Node* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {
            Node* y = z->parent->parent->left;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

template<typename Key, typename Value>
bool RBTree<Key, Value>::search(Key key, Value& value) {
    Node* x = root;
    while (x != nil) {
        if (key == x->key) {
            value = x->value;
            return true;
        } else if (key < x->key) x = x->left;
        else x = x->right;
    }
    return false;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::remove(Key key) {
    Node* z = root;
    while (z != nil) {
        if (key == z->key) break;
        else if (key < z->key) z = z->left;
        else z = z->right;
    }
    if (z == nil) return;

    Node* y = z;
    Node* x;
    Color yOriginalColor = y->color;
    if (z->left == nil) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == nil) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z) x->parent = y;
        else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    if (yOriginalColor == BLACK) deleteFixup(x);
    delete z;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::transplant(Node* u, Node* v) {
    if (u->parent == nil) root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    v->parent = u->parent;
}

template<typename Key, typename Value>
typename RBTree<Key, Value>::Node* RBTree<Key, Value>::minimum(Node* x) {
    while (x->left != nil) x = x->left;
    return x;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::deleteFixup(Node* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {
            Node* w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::inorderHelper(Node* node) {
    if (node != nil) {
        inorderHelper(node->left);
        std::cout << node->key << " ";
        inorderHelper(node->right);
    }
}

template<typename Key, typename Value>
void RBTree<Key, Value>::inorder() {
    inorderHelper(root);
    std::cout << std::endl;
}

#endif // RBTREE_H
