#ifndef GRAPH_H
#define GRAPH_H

#include "Queue.h"

using namespace std;

class Graph {
private:
    struct AdjNode {
        int index;
        AdjNode* next;
        AdjNode(int i) : index(i), next(NULL) {}
    };
    int* vertexId;
    AdjNode** adj;
    int capacity;
    int vertices;
    int roads;

    void grow() {
        int newCapacity = capacity * 2;
        int* newIds = new int[newCapacity];
        AdjNode** newAdj = new AdjNode*[newCapacity];
        for (int i = 0; i < newCapacity; ++i) newAdj[i] = NULL;
        for (int i = 0; i < vertices; ++i) {
            newIds[i] = vertexId[i];
            newAdj[i] = adj[i];
        }
        delete[] vertexId;
        delete[] adj;
        vertexId = newIds;
        adj = newAdj;
        capacity = newCapacity;
    }
    bool hasEdge(int a, int b) const {
        AdjNode* p = adj[a];
        while (p) {
            if (p->index == b) return true;
            p = p->next;
        }
        return false;
    }
    void addOneWay(int from, int to) {
        AdjNode* node = new AdjNode(to);
        AdjNode* p = adj[from];
        AdjNode* previous = NULL;
        while (p && vertexId[p->index] < vertexId[to]) {
            previous = p;
            p = p->next;
        }
        if (!previous) {
            node->next = adj[from];
            adj[from] = node;
        } else {
            node->next = previous->next;
            previous->next = node;
        }
    }
    bool removeOneWay(int from, int to) {
        AdjNode* p = adj[from];
        AdjNode* previous = NULL;
        while (p && p->index != to) {
            previous = p;
            p = p->next;
        }
        if (!p) return false;
        if (!previous) adj[from] = p->next;
        else previous->next = p->next;
        delete p;
        return true;
    }
    void dfsVisit(int u, bool visited[], int order[], int& count) const {
        visited[u] = true;
        order[count++] = u;
        AdjNode* p = adj[u];
        while (p) {
            if (!visited[p->index]) dfsVisit(p->index, visited, order, count);
            p = p->next;
        }
    }
    bool cycleVisit(int u, int parent, bool visited[]) const {
        visited[u] = true;
        AdjNode* p = adj[u];
        while (p) {
            int v = p->index;
            if (!visited[v]) {
                if (cycleVisit(v, u, visited)) return true;
            } else if (v != parent) {
                return true;
            }
            p = p->next;
        }
        return false;
    }
public:
    Graph() : capacity(16), vertices(0), roads(0) {
        vertexId = new int[capacity];
        adj = new AdjNode*[capacity];
        for (int i = 0; i < capacity; ++i) adj[i] = NULL;
    }
    ~Graph() {
        for (int i = 0; i < vertices; ++i) {
            AdjNode* p = adj[i];
            while (p) {
                AdjNode* next = p->next;
                delete p;
                p = next;
            }
        }
        delete[] vertexId;
        delete[] adj;
    }
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    int addVertex(int id) {
        if (vertices == capacity) grow();
        vertexId[vertices] = id;
        adj[vertices] = NULL;
        return vertices++;
    }
    int getVertexCount() const { return vertices; }
    int getRoadCount() const { return roads; }
    int getID(int index) const { return vertexId[index]; }
    int degree(int index) const {
        int count = 0;
        AdjNode* p = adj[index];
        while (p) { ++count; p = p->next; }
        return count;
    }
    bool hasRoad(int a, int b) const { return hasEdge(a, b); }
    bool addRoad(int a, int b) {
        if (a == b || hasEdge(a, b)) return false;
        addOneWay(a, b);
        addOneWay(b, a);
        ++roads;
        return true;
    }
    bool removeRoad(int a, int b) {
        if (!hasEdge(a, b)) return false;
        removeOneWay(a, b);
        removeOneWay(b, a);
        --roads;
        return true;
    }
    int getNeighbours(int start, int output[]) const {
        int count = 0;
        AdjNode* p = adj[start];
        while (p) { output[count++] = p->index; p = p->next; }
        return count;
    }
    int bfs(int start, int order[], int hops[], int parent[]) const {
        bool* visited = new bool[vertices];
        for (int i = 0; i < vertices; ++i) {
            visited[i] = false; hops[i] = -1; parent[i] = -1;
        }
        Queue<int> q(vertices);
        int count = 0;
        visited[start] = true; hops[start] = 0; q.enqueue(start);
        while (!q.empty()) {
            int u = q.dequeue();
            order[count++] = u;
            AdjNode* p = adj[u];
            while (p) {
                int v = p->index;
                if (!visited[v]) {
                    visited[v] = true;
                    hops[v] = hops[u] + 1;
                    parent[v] = u;
                    q.enqueue(v);
                }
                p = p->next;
            }
        }
        delete[] visited;
        return count;
    }
    int dfs(int start, int order[]) const {
        bool* visited = new bool[vertices];
        for (int i = 0; i < vertices; ++i) visited[i] = false;
        int count = 0;
        dfsVisit(start, visited, order, count);
        delete[] visited;
        return count;
    }
    int components(int labels[]) const {
        bool* visited = new bool[vertices];
        for (int i = 0; i < vertices; ++i) { visited[i] = false; labels[i] = -1; }
        int componentCount = 0;
        for (int i = 0; i < vertices; ++i) {
            if (visited[i]) continue;
            Queue<int> q(vertices);
            visited[i] = true; labels[i] = componentCount; q.enqueue(i);
            while (!q.empty()) {
                int u = q.dequeue();
                AdjNode* p = adj[u];
                while (p) {
                    int v = p->index;
                    if (!visited[v]) { visited[v] = true; labels[v] = componentCount; q.enqueue(v); }
                    p = p->next;
                }
            }
            ++componentCount;
        }
        delete[] visited;
        return componentCount;
    }
    bool hasCycle() const {
        bool* visited = new bool[vertices];
        for (int i = 0; i < vertices; ++i) visited[i] = false;
        bool found = false;
        for (int i = 0; i < vertices && !found; ++i)
            if (!visited[i]) found = cycleVisit(i, -1, visited);
        delete[] visited;
        return found;
    }
};
#endif
