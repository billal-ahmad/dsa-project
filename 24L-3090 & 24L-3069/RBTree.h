// RBTree.h — template-based Red-Black Tree implementation.
// Provides O(log N) worst-case insert, search, remove, and predecessor lookup.
// Duplicate keys are not permitted; inserting an existing key updates its value.

#ifndef RBTREE_H
#define RBTREE_H

#include <iostream>

template<typename Key, typename Value>
class RBTree {
private:
    enum Color { RED, BLACK };

    // Internal tree node storing a key-value pair, color, and three pointers.
    struct Node {
        Key    key;
        Value  value;
        Color  color;
        Node*  left;
        Node*  right;
        Node*  parent;

        Node(Key k, Value v)
            : key(k), value(v), color(RED),
              left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;  // root of the tree
    Node* nil;   // sentinel BLACK leaf shared by all null pointers

    // Rotates node x to the left, promoting its right child.
    void leftRotate(Node* x);

    // Rotates node x to the right, promoting its left child.
    void rightRotate(Node* x);

    // Restores Red-Black properties after an insertion.
    void insertFixup(Node* z);

    // Restores Red-Black properties after a deletion.
    void deleteFixup(Node* x);

    // Replaces the subtree rooted at u with the subtree rooted at v.
    void transplant(Node* u, Node* v);

    // min-max: returns the node with the smallest key in the subtree rooted at x.
    Node* minimum(Node* x);

    // Recursive helper for printing keys in ascending order.
    void inorderHelper(Node* node);

    // Recursively frees all nodes in the subtree rooted at node.
    void destroyTree(Node* node);

    // Recursive helper for inorderTraverse.
    template<typename Func>
    void inorderTraverseHelper(Node* node, Func callback);

public:
    RBTree();
    ~RBTree();

    // Inserts the key-value pair into the tree.
    // If the key already exists, its value is updated and no new node is created.
    void insert(Key key, Value value);

    // Searches for the given key. Returns true and sets value if found.
    bool search(Key key, Value& value);

    // Removes the node with the given key. No-op if key is not found.
    void remove(Key key);

    // Finds the node with the largest key strictly less than the given key.
    // min-max: equivalent to finding the maximum among all keys below the target.
    // Returns true and sets value if such a predecessor exists; false otherwise.
    bool findPredecessor(Key key, Value& value);

    // Traverses the tree in ascending key order, invoking callback(key, value)
    // for each node.
    template<typename Func>
    void inorderTraverse(Func callback);

    // Prints all keys in ascending order to stdout.
    void inorder();
};

// ─────────────────────────────────────────────
// Constructor / Destructor
// ─────────────────────────────────────────────

template<typename Key, typename Value>
RBTree<Key, Value>::RBTree() {
    nil = new Node(Key(), Value());
    nil->color = BLACK;
    nil->left  = nil;
    nil->right = nil;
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

// ─────────────────────────────────────────────
// Rotations
// ─────────────────────────────────────────────

template<typename Key, typename Value>
void RBTree<Key, Value>::leftRotate(Node* x) {
    Node* y  = x->right;
    x->right = y->left;
    if (y->left != nil) y->left->parent = x;
    y->parent = x->parent;
    if      (x->parent == nil)        root          = y;
    else if (x == x->parent->left)    x->parent->left  = y;
    else                               x->parent->right = y;
    y->left   = x;
    x->parent = y;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::rightRotate(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    if (y->right != nil) y->right->parent = x;
    y->parent = x->parent;
    if      (x->parent == nil)        root          = y;
    else if (x == x->parent->right)   x->parent->right = y;
    else                               x->parent->left  = y;
    y->right  = x;
    x->parent = y;
}

// ─────────────────────────────────────────────
// Insert
// ─────────────────────────────────────────────

template<typename Key, typename Value>
void RBTree<Key, Value>::insert(Key key, Value value) {
    // If the key already exists, update its value in-place and return.
    Node* existing = root;
    while (existing != nil) {
        if      (key == existing->key) { existing->value = value; return; }
        else if (key <  existing->key) existing = existing->left;
        else                           existing = existing->right;
    }

    // Standard BST insertion
    Node* z = new Node(key, value);
    Node* y = nil;
    Node* x = root;
    while (x != nil) {
        y = x;
        if (z->key < x->key) x = x->left;
        else                  x = x->right;
    }
    z->parent = y;
    if      (y == nil)        root        = z;
    else if (z->key < y->key) y->left     = z;
    else                      y->right    = z;
    z->left  = nil;
    z->right = nil;
    z->color = RED;
    insertFixup(z);
}

template<typename Key, typename Value>
void RBTree<Key, Value>::insertFixup(Node* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            Node* y = z->parent->parent->right;  // uncle
            if (y->color == RED) {
                // Case 1: uncle is RED — recolor and move up
                z->parent->color         = BLACK;
                y->color                 = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    // Case 2: uncle is BLACK, z is right child — left rotate
                    z = z->parent;
                    leftRotate(z);
                }
                // Case 3: uncle is BLACK, z is left child — right rotate
                z->parent->color         = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {
            Node* y = z->parent->parent->left;   // uncle
            if (y->color == RED) {
                // Case 1: uncle is RED — recolor and move up
                z->parent->color         = BLACK;
                y->color                 = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    // Case 2: uncle is BLACK, z is left child — right rotate
                    z = z->parent;
                    rightRotate(z);
                }
                // Case 3: uncle is BLACK, z is right child — left rotate
                z->parent->color         = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

// ─────────────────────────────────────────────
// Search
// ─────────────────────────────────────────────

template<typename Key, typename Value>
bool RBTree<Key, Value>::search(Key key, Value& value) {
    Node* x = root;
    while (x != nil) {
        if      (key == x->key) { value = x->value; return true; }
        else if (key <  x->key) x = x->left;
        else                    x = x->right;
    }
    return false;
}

// ─────────────────────────────────────────────
// Predecessor lookup
// ─────────────────────────────────────────────

template<typename Key, typename Value>
bool RBTree<Key, Value>::findPredecessor(Key key, Value& value) {
    // Walk the tree keeping track of the largest key seen that is still < target.
    // min-max: this is the maximum of the set { k in tree | k < key }.
    Node* x    = root;
    Node* best = nil;
    while (x != nil) {
        if (x->key < key) {
            best = x;      // new best candidate
            x    = x->right;  // look for a larger key still below target
        } else {
            x = x->left;   // key >= target, restrict to left subtree
        }
    }
    if (best != nil) { value = best->value; return true; }
    return false;
}

// ─────────────────────────────────────────────
// Remove
// ─────────────────────────────────────────────

template<typename Key, typename Value>
void RBTree<Key, Value>::remove(Key key) {
    // Locate the node to delete
    Node* z = root;
    while (z != nil) {
        if      (key == z->key) break;
        else if (key <  z->key) z = z->left;
        else                    z = z->right;
    }
    if (z == nil) return;  // key not found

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
        // min-max: in-order successor is the minimum of the right subtree
        y              = minimum(z->right);
        yOriginalColor = y->color;
        x              = y->right;
        if (y->parent == z) {
            x->parent = y;
        } else {
            transplant(y, y->right);
            y->right         = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left         = z->left;
        y->left->parent = y;
        y->color        = z->color;
    }
    if (yOriginalColor == BLACK) deleteFixup(x);
    delete z;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::transplant(Node* u, Node* v) {
    if      (u->parent == nil)       root             = v;
    else if (u == u->parent->left)   u->parent->left  = v;
    else                             u->parent->right = v;
    v->parent = u->parent;
}

template<typename Key, typename Value>
typename RBTree<Key, Value>::Node* RBTree<Key, Value>::minimum(Node* x) {
    // min-max: leftmost node holds the smallest key in the subtree
    while (x->left != nil) x = x->left;
    return x;
}

template<typename Key, typename Value>
void RBTree<Key, Value>::deleteFixup(Node* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            Node* w = x->parent->right;  // sibling
            if (w->color == RED) {
                // Case 1: sibling is RED
                w->color           = BLACK;
                x->parent->color   = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                // Case 2: both of sibling's children are BLACK
                w->color = RED;
                x        = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    // Case 3: sibling's right child is BLACK
                    w->left->color = BLACK;
                    w->color       = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                // Case 4: sibling's right child is RED
                w->color           = x->parent->color;
                x->parent->color   = BLACK;
                w->right->color    = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {
            Node* w = x->parent->left;   // sibling
            if (w->color == RED) {
                // Case 1: sibling is RED
                w->color           = BLACK;
                x->parent->color   = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                // Case 2: both of sibling's children are BLACK
                w->color = RED;
                x        = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    // Case 3: sibling's left child is BLACK
                    w->right->color = BLACK;
                    w->color        = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                // Case 4: sibling's left child is RED
                w->color           = x->parent->color;
                x->parent->color   = BLACK;
                w->left->color     = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

// ─────────────────────────────────────────────
// Traversal
// ─────────────────────────────────────────────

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

template<typename Key, typename Value>
template<typename Func>
void RBTree<Key, Value>::inorderTraverse(Func callback) {
    inorderTraverseHelper(root, callback);
}

template<typename Key, typename Value>
template<typename Func>
void RBTree<Key, Value>::inorderTraverseHelper(Node* node, Func callback) {
    if (node != nil) {
        inorderTraverseHelper(node->left, callback);
        callback(node->key, node->value);
        inorderTraverseHelper(node->right, callback);
    }
}

#endif // RBTREE_H
