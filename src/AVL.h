// AVL.h - Data Structure 3: self-balancing AVL tree.
//
// Same ordering as BST.h: nodes are ordered by (key, id). After every insert
// the heights are updated and rotations keep the two sides of each node
// within one level, so the height is always O(log n).
#ifndef AVL_H
#define AVL_H

#include <string>
#include "DynamicArray.h"
#include "Item.h"

class AVL {
private:
    struct Node {
        std::string key;
        int id;
        const Item *item;
        Node *left;
        Node *right;
        int height;  // a leaf has height 1
        Node(const std::string &k, const Item *i)
            : key(k), id(i->id), item(i), left(nullptr), right(nullptr),
              height(1) {}
    };

    Node *root;
    int count;

    // Negative: (key, id) comes before the node. Zero: equal. Positive: after.
    static int compare(const std::string &key, int id, const Node *node) {
        int c = key.compare(node->key);
        if (c != 0) return c;
        if (id < node->id) return -1;
        if (id > node->id) return 1;
        return 0;
    }

    static int heightOf(const Node *node) { return node ? node->height : 0; }

    static void updateHeight(Node *node) {
        int l = heightOf(node->left);
        int r = heightOf(node->right);
        node->height = (l > r ? l : r) + 1;
    }

    // Positive: left side is taller. Negative: right side is taller.
    static int balanceFactor(const Node *node) {
        return heightOf(node->left) - heightOf(node->right);
    }

    //       y            x
    //      / \          / \
    //     x   C   ->   A   y
    //    / \              / \
    //   A   B            B   C
    static Node *rotateRight(Node *y) {
        Node *x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);  // y is now lower, so it is updated first
        updateHeight(x);
        return x;
    }

    // Mirror image of rotateRight.
    static Node *rotateLeft(Node *x) {
        Node *y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Repairs one node and returns the new root of its subtree. O(1)
    static Node *rebalance(Node *node) {
        updateHeight(node);
        int balance = balanceFactor(node);

        if (balance > 1) {                       // left side too tall
            if (balanceFactor(node->left) < 0)   // LR case: extra rotation
                node->left = rotateLeft(node->left);
            return rotateRight(node);            // LL case
        }
        if (balance < -1) {                      // right side too tall
            if (balanceFactor(node->right) > 0)  // RL case: extra rotation
                node->right = rotateRight(node->right);
            return rotateLeft(node);             // RR case
        }
        return node;
    }

    // Recursion is safe here because the depth is only O(log n).
    Node *insertAt(Node *node, const std::string &key, const Item *item,
                   bool &inserted) {
        if (!node) {
            inserted = true;
            return new Node(key, item);
        }
        int c = compare(key, item->id, node);
        if (c == 0) return node;  // duplicate
        if (c < 0) node->left = insertAt(node->left, key, item, inserted);
        else node->right = insertAt(node->right, key, item, inserted);
        return rebalance(node);
    }

    void collectAt(const Node *node, const std::string &key,
                   DynamicArray<const Item *> &results) const {
        if (!node) return;
        int c = key.compare(node->key);
        if (c <= 0) collectAt(node->left, key, results);
        if (c == 0) results.add(node->item);
        if (c >= 0) collectAt(node->right, key, results);
    }

    static void destroy(Node *node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // Returns the real height, or -1 if any node breaks the AVL rule.
    static int checkedHeight(const Node *node) {
        if (!node) return 0;
        int l = checkedHeight(node->left);
        int r = checkedHeight(node->right);
        if (l < 0 || r < 0 || l - r > 1 || r - l > 1) return -1;
        int h = (l > r ? l : r) + 1;
        return h == node->height ? h : -1;
    }

public:
    AVL() : root(nullptr), count(0) {}
    ~AVL() { destroy(root); }
    AVL(const AVL &) = delete;
    AVL &operator=(const AVL &) = delete;

    // O(log n) even in the worst case. Returns false for a duplicate.
    bool insert(const std::string &key, const Item *item) {
        bool inserted = false;
        root = insertAt(root, key, item, inserted);
        if (inserted) count++;
        return inserted;
    }

    // O(log n) even in the worst case. Returns nullptr if not found.
    const Item *find(const std::string &key, int id) const {
        const Node *current = root;
        while (current) {
            int c = compare(key, id, current);
            if (c == 0) return current->item;
            current = c < 0 ? current->left : current->right;
        }
        return nullptr;
    }

    // Collects all items with this key in id order: O(log n + k).
    void collect(const std::string &key,
                 DynamicArray<const Item *> &results) const {
        collectAt(root, key, results);
    }

    int height() const { return heightOf(root); }
    int size() const { return count; }
    bool isBalanced() const { return checkedHeight(root) >= 0; }
};

// Lost and found store with one tree per search type.
class AVLStore {
private:
    DynamicArray<Item *> items;  // owns the records; both trees point to them
    AVL byCategory;
    AVL byLocation;

public:
    AVLStore() {}
    AVLStore(const AVLStore &) = delete;
    AVLStore &operator=(const AVLStore &) = delete;
    ~AVLStore() {
        for (int i = 0; i < items.size(); i++) delete items[i];
    }

    void insert(const Item &item) {
        Item *copy = new Item(item);
        if (!byCategory.insert(copy->category, copy)) {
            delete copy;  // duplicate record
            return;
        }
        byLocation.insert(copy->location, copy);
        items.add(copy);
    }

    const Item *find(const std::string &category, int id) const {
        return byCategory.find(category, id);
    }

    void searchByCategory(const std::string &category,
                          DynamicArray<const Item *> &results) const {
        byCategory.collect(category, results);
    }

    void searchByLocation(const std::string &location,
                          DynamicArray<const Item *> &results) const {
        byLocation.collect(location, results);
    }

    int size() const { return items.size(); }
    int height() const { return byCategory.height(); }
    bool isBalanced() const {
        return byCategory.isBalanced() && byLocation.isBalanced();
    }
};

#endif
