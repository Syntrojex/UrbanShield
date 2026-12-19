#ifndef JUNCTION_H
#define JUNCTION_H

#include <string>

using namespace std;

struct Junction {
    int id;
    string name;
    string type;
    int vertexIndex;

    Junction() : id(0), name(""), type(""), vertexIndex(-1) {}
    Junction(int i, const string& n, const string& t)
        : id(i), name(n), type(t), vertexIndex(-1) {}
};

#endif
