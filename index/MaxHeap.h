
using namespace std;
#ifndef MAXHEAP_H
#define MAXHEAP_H

template <typename T, typename Better>
class MaxHeap {
private:
    T* data;
    int capacity;
    int count;
    Better better;
    void swapAt(int a, int b) { T t = data[a]; data[a] = data[b]; data[b] = t; }
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (!better(data[i], data[p])) break;
            swapAt(i, p); i = p;
        }
    }
    void siftDown(int i) {
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < count && better(data[l], data[best])) best = l;
            if (r < count && better(data[r], data[best])) best = r;
            if (best == i) break;
            swapAt(i, best); i = best;
        }
    }
    void grow() {
        int nc = capacity * 2; T* a = new T[nc];
        for (int i = 0; i < count; ++i) a[i] = data[i];
        delete[] data; data = a; capacity = nc;
    }
public:
    MaxHeap() : data(new T[16]), capacity(16), count(0), better(Better()) {}
    ~MaxHeap() { delete[] data; }
    MaxHeap(const MaxHeap&) = delete;
    MaxHeap& operator=(const MaxHeap&) = delete;
    int size() const { return count; }
    bool empty() const { return count == 0; }
    void insert(const T& value) {
        if (count == capacity) grow();
        data[count] = value; siftUp(count); ++count;
    }
    T peek() const { return count ? data[0] : T(); }
    T extractMax() {
        if (!count) return T();
        T result = data[0]; data[0] = data[count - 1]; --count;
        if (count) siftDown(0);
        return result;
    }
    bool removeByID(int id) {
        int i = 0;
        while (i < count && data[i]->id != id) ++i;
        if (i == count) return false;
        data[i] = data[count - 1]; --count;
        if (i < count) {
            if (i > 0 && better(data[i], data[(i - 1) / 2])) siftUp(i);
            else siftDown(i);
        }
        return true;
    }
};

#endif
