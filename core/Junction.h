#ifndef JUNCTION_H
#define JUNCTION_H

#include <string>

using namespace std;

struct Junction {
    int id;
    string name;
    string type;

    Junction() : id(0), name(""), type("") {}
    Junction(int i, const string& n, const string& t)
        : id(i), name(n), type(t) {}
};

#endif
