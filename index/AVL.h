#ifndef AVL_H
#define AVL_H


using namespace std;

template <typename K, typename V>
class AVL {
private:
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        int height;
        Node(const K& k, const V& v)
            : key(k), value(v), left(NULL), right(NULL), height(1) {}
    };
    Node* root;

    int h(Node* n) const { return n ? n->height : 0; }
    int balance(Node* n) const { return n ? h(n->left) - h(n->right) : 0; }
    void update(Node* n) {
        if (n) {
            int leftHeight = h(n->left);
            int rightHeight = h(n->right);
            if (leftHeight > rightHeight)
                n->height = leftHeight + 1;
            else
                n->height = rightHeight + 1;
        }
    }
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t = x->right;
        x->right = y; y->left = t;
        update(y); update(x);
        return x;
    }
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t = y->left;
        y->left = x; x->right = t;
        update(x); update(y);
        return y;
    }
    Node* insertNode(Node* n, const K& key, const V& value, bool& inserted) {
        if (!n) { inserted = true; return new Node(key, value); }
        if (key < n->key) n->left = insertNode(n->left, key, value, inserted);
        else if (n->key < key) n->right = insertNode(n->right, key, value, inserted);
        else return n;
        update(n);
        int b = balance(n);
        if (b > 1 && key < n->left->key) return rotateRight(n);             // LL
        if (b < -1 && n->right->key < key) return rotateLeft(n);           // RR
        if (b > 1 && n->left->key < key) { n->left = rotateLeft(n->left); return rotateRight(n); } // LR
        if (b < -1 && key < n->right->key) { n->right = rotateRight(n->right); return rotateLeft(n); } // RL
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
    void inorder(Node* n, void (*visit)(const V&, void*), void* ctx) const {
        if (!n) return;
        inorder(n->left, visit, ctx); visit(n->value, ctx); inorder(n->right, visit, ctx);
    }
    void preorderKeys(Node* n, void (*visit)(const K&, void*), void* ctx) const {
        if (!n) return;
        visit(n->key, ctx); preorderKeys(n->left, visit, ctx); preorderKeys(n->right, visit, ctx);
    }
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }
public:
    AVL() : root(NULL) {}
    ~AVL() { destroy(root); }
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    bool insert(const K& key, const V& value) {
        bool inserted = false; root = insertNode(root, key, value, inserted); return inserted;
    }
    V* find(const K& key) {
        Node* n = findNode(root, key); return n ? &n->value : NULL;
    }
    const V* find(const K& key) const {
        Node* n = findNode(root, key); return n ? &n->value : NULL;
    }
    void forEachInOrder(void (*visit)(const V&, void*), void* ctx) const { inorder(root, visit, ctx); }
    void forEachPreOrderKey(void (*visit)(const K&, void*), void* ctx) const { preorderKeys(root, visit, ctx); }
};

#endif
