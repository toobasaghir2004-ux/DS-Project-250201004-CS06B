// BST.h - Data Structure 2: unbalanced binary search tree.
//
// Nodes are ordered by (key, id). The key is a category or a location, and
// the unique id separates items that share it. All loops are iterative,
// because sorted input can make the tree as deep as the number of items and
// recursion would overflow the call stack.
#ifndef BST_H
#define BST_H

#include <string>
#include "DynamicArray.h"
#include "Item.h"

class BST {
private:
    struct Node {
        std::string key;
        int id;
        const Item *item;
        Node *left;
        Node *right;
        Node(const std::string &k, const Item *i)
            : key(k), id(i->id), item(i), left(nullptr), right(nullptr) {}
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

public:
    BST() : root(nullptr), count(0) {}
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    // Deletes all nodes without recursion: rotate left children up until the
    // root has none, then delete the root and continue to the right.
    ~BST() {
        while (root) {
            if (root->left) {
                Node *l = root->left;
                root->left = l->right;
                l->right = root;
                root = l;
            } else {
                Node *next = root->right;
                delete root;
                root = next;
            }
        }
    }

    // Average O(log n), worst O(n). Returns false for a duplicate.
    bool insert(const std::string &key, const Item *item) {
        Node *parent = nullptr;
        Node *current = root;
        int c = 0;
        while (current) {
            c = compare(key, item->id, current);
            if (c == 0) return false;
            parent = current;
            current = c < 0 ? current->left : current->right;
        }

        Node *node = new Node(key, item);
        if (!parent) root = node;
        else if (c < 0) parent->left = node;
        else parent->right = node;
        count++;
        return true;
    }

    // Average O(log n), worst O(n). Returns nullptr if not found.
    const Item *find(const std::string &key, int id) const {
        Node *current = root;
        while (current) {
            int c = compare(key, id, current);
            if (c == 0) return current->item;
            current = c < 0 ? current->left : current->right;
        }
        return nullptr;
    }

    // Collects all items with this key in id order: O(h + k) for k matches.
    // In-order traversal with our own stack; parts that cannot match are
    // skipped.
    void collect(const std::string &key,
                 DynamicArray<const Item *> &results) const {
        DynamicArray<Node *> stack;
        int top = 0;  // number of nodes on the stack
        Node *current = root;
        while (current || top > 0) {
            while (current) {
                if (current->key < key) {
                    current = current->right;  // node and left side too small
                } else {
                    if (top == stack.size()) stack.add(current);
                    else stack[top] = current;
                    top++;
                    current = current->left;
                }
            }
            if (top == 0) break;
            Node *node = stack[--top];
            if (node->key != key) break;  // everything after is larger
            results.add(node->item);
            current = node->right;
        }
    }

    // Number of levels, counted level by level. O(n)
    int height() const {
        if (!root) return 0;
        DynamicArray<Node *> queue;
        queue.add(root);
        int levels = 0;
        int start = 0;
        while (start < queue.size()) {
            int end = queue.size();
            for (int i = start; i < end; i++) {
                Node *node = queue[i];
                if (node->left) queue.add(node->left);
                if (node->right) queue.add(node->right);
            }
            start = end;
            levels++;
        }
        return levels;
    }

    int size() const { return count; }
};

// Lost and found store with one tree per search type.
class BSTStore {
private:
    DynamicArray<Item *> items;  // owns the records; both trees point to them
    BST byCategory;
    BST byLocation;

public:
    BSTStore() {}
    BSTStore(const BSTStore &) = delete;
    BSTStore &operator=(const BSTStore &) = delete;
    ~BSTStore() {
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
};

#endif
