#ifndef HASHMAP_H
#define HASHMAP_H

template <typename K, typename V>
class HashMap {
private:
    struct Entry {
        K key; V value; Entry* next;
        Entry(const K& k, const V& v) : key(k), value(v), next(NULL) {}
    };
    Entry** buckets;
    int capacity;
    int count;

    int indexFor(const K& key) const { return (int)(key % capacity); }
    bool isPrime(int n) const {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; ++i) if (n % i == 0) return false;
        return true;
    }
    int nextPrime(int n) const { while (!isPrime(n)) ++n; return n; }
    void resizeTable() {
        int newCap = nextPrime(capacity * 2);
        Entry** fresh = new Entry*[newCap];
        for (int i = 0; i < newCap; ++i) fresh[i] = NULL;
        for (int i = 0; i < capacity; ++i) {
            Entry* cur = buckets[i];
            while (cur) {
                Entry* nxt = cur->next;
                int idx = (int)(cur->key % newCap);
                cur->next = fresh[idx]; fresh[idx] = cur;
                cur = nxt;
            }
        }
        delete[] buckets; buckets = fresh; capacity = newCap;
    }
public:
    HashMap() : capacity(11), count(0) {
        buckets = new Entry*[capacity];
        for (int i = 0; i < capacity; ++i) buckets[i] = NULL;
    }
    ~HashMap() {
        for (int i = 0; i < capacity; ++i) {
            Entry* cur = buckets[i];
            while (cur) { Entry* nxt = cur->next; delete cur; cur = nxt; }
        }
        delete[] buckets;
    }
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    int size() const { return count; }
    int getCapacity() const { return capacity; }
    V* find(const K& key) {
        Entry* cur = buckets[indexFor(key)];
        while (cur) { if (!(cur->key < key) && !(key < cur->key)) return &cur->value; cur = cur->next; }
        return NULL;
    }
    const V* find(const K& key) const {
        Entry* cur = buckets[indexFor(key)];
        while (cur) { if (!(cur->key < key) && !(key < cur->key)) return &cur->value; cur = cur->next; }
        return NULL;
    }
    bool insert(const K& key, const V& value) {
        if (find(key)) return false;
        int idx = indexFor(key);
        Entry* e = new Entry(key, value); e->next = buckets[idx]; buckets[idx] = e; ++count;
        if ((double)(count) / capacity > 0.75) resizeTable();
        return true;
    }
    bool erase(const K& key) {
        int idx = indexFor(key); Entry* cur = buckets[idx]; Entry* prev = NULL;
        while (cur) {
            if (!(cur->key < key) && !(key < cur->key)) {
                if (prev) prev->next = cur->next; else buckets[idx] = cur->next;
                delete cur; --count; return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }
};

#endif
