#ifndef CITYGRID_H
#define CITYGRID_H

#include <string>
#include "../core/Junction.h"
#include "../core/Incident.h"
#include "../index/AVL.h"
#include "../index/BST.h"
#include "../index/HashMap.h"
#include "../index/MaxHeap.h"
#include "../graph/Graph.h"

using namespace std;

struct IncidentBetter {
    bool operator()(const Incident* a, const Incident* b) const {
        return higherPriority(a, b);
    }
};

class CityGrid {
private:
    AVL<int, Junction> junctions;
    BST<int, Incident*> incidents;
    HashMap<int, Incident*> incidentIndex;
    MaxHeap<Incident*, IncidentBetter> pending;
    Graph graph;

    static string trim(const string& s);
    static bool parseInt(const string& s, int& value, int minV, int maxV);
    static bool validType(const string& s);
    static bool validCategory(const string& s);
    static int split(const string& line, char delim, string* out, int maxParts);
    static void printJunction(const Junction& j, void* ctx);
    static void printIncident(Incident* const& i, void* ctx);
    static void printJunctionKey(const int& id, void* ctx);
    static void printIncidentKey(const int& id, void* ctx);
    void loadJunctions(const string& filename);
    void loadIncidents(const string& filename);
    void loadRoads(const string& filename);
    void executeScript(const string& filename);
    void executeCommand(const string& line, int lineNo);
    void closeIncident(Incident* incident);
public:
    CityGrid() = default;
    void run(const string& junctionFile, const string& incidentFile,
             const string& roadsFile, const string& scriptFile);
};

#endif
