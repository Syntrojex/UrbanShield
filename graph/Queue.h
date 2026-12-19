
using namespace std;
#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class Queue {
private:
    T* data;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;
public:
    Queue(int size) : capacity(size + 1), frontIndex(0), rearIndex(0), count(0) {
        data = new T[capacity];
    }
    ~Queue() { delete[] data; }
    bool empty() const { return count == 0; }
    void enqueue(const T& value) {
        data[rearIndex] = value;
        rearIndex = (rearIndex + 1) % capacity;
        ++count;
    }
    T dequeue() {
        T value = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        --count;
        return value;
    }
};
#endif
