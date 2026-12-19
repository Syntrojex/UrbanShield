
using namespace std;
#ifndef BST_H
#define BST_H

template <typename K, typename V>
class BST {
private:
    struct Node {
        K key; V value; Node* left; Node* right;
        Node(const K& k, const V& v) : key(k), value(v), left(NULL), right(NULL) {}
    };
    Node* root;

    Node* insertNode(Node* n, const K& key, const V& value, bool& inserted) {
        if (!n) { inserted = true; return new Node(key, value); }
        if (key < n->key) n->left = insertNode(n->left, key, value, inserted);
        else if (n->key < key) n->right = insertNode(n->right, key, value, inserted);
        return n;
    }
    Node* findNode(Node* n, const K& key) const {
        while (n) {
            if (key < n->key) n = n->left;
            else if (n->key < key) n = n->right;
            else return n;
        }
        return NULL;
    }
    Node* minNode(Node* n) const { while (n && n->left) n = n->left; return n; }
    Node* eraseNode(Node* n, const K& key, bool& erased, V* removed) {
        if (!n) return NULL;
        if (key < n->key) n->left = eraseNode(n->left, key, erased, removed);
        else if (n->key < key) n->right = eraseNode(n->right, key, erased, removed);
        else {
            erased = true;
            if (removed) *removed = n->value;
            if (!n->left) { Node* r = n->right; delete n; return r; }
            if (!n->right) { Node* l = n->left; delete n; return l; }
            Node* s = minNode(n->right);
            n->key = s->key;
            n->value = s->value;
            bool dummy = false;
            n->right = eraseNode(n->right, s->key, dummy, NULL);
        }
        return n;
    }
    void inorder(Node* n, void (*visit)(const V&, void*), void* ctx) const {
        if (!n) return;
        inorder(n->left, visit, ctx); visit(n->value, ctx); inorder(n->right, visit, ctx);
    }
    void preorderKeys(Node* n, void (*visit)(const K&, void*), void* ctx) const {
        if (!n) return;
        visit(n->key, ctx); preorderKeys(n->left, visit, ctx); preorderKeys(n->right, visit, ctx);
    }
    void destroy(Node* n, bool deleteValues) {
        if (!n) return;
        destroy(n->left, deleteValues); destroy(n->right, deleteValues);
        if (deleteValues) delete n->value;
        delete n;
    }
public:
    BST() : root(NULL) {}
    ~BST() { destroy(root, true); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    bool insert(const K& key, const V& value) {
        bool inserted = false; root = insertNode(root, key, value, inserted); return inserted;
    }
    V find(const K& key) const {
        Node* n = findNode(root, key); return n ? n->value : V();
    }
    bool contains(const K& key) const { return findNode(root, key) != NULL; }
    bool erase(const K& key) {
        bool erased = false;
        V removedValue = V();
        root = eraseNode(root, key, erased, &removedValue);
        // The BST owns pointer values. Delete the removed object exactly once.
        if (erased) delete removedValue;
        return erased;
    }
    void forEachInOrder(void (*visit)(const V&, void*), void* ctx) const { inorder(root, visit, ctx); }
    void forEachPreOrderKey(void (*visit)(const K&, void*), void* ctx) const { preorderKeys(root, visit, ctx); }
};

#endif
