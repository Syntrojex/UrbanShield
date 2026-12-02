#ifndef INCIDENT_H
#define INCIDENT_H

#include <string>

using namespace std;

struct Incident {
    int id;
    int junctionID;
    string category;
    int severity;
    int timestamp;
    string status;

    Incident() : id(0), junctionID(0), category(""), severity(1),
                 timestamp(0), status("REPORTED") {}
    Incident(int i, int j, const string& c, int s, int tm)
        : id(i), junctionID(j), category(c), severity(s),
          timestamp(tm), status("REPORTED") {}
};

// True when a has higher priority than b.
inline bool higherPriority(const Incident* a, const Incident* b) {
    if (a->severity != b->severity) return a->severity > b->severity;
    if (a->timestamp != b->timestamp) return a->timestamp < b->timestamp;
    return a->id < b->id;
}

#endif
