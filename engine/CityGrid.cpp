#include "CityGrid.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

string CityGrid::trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t')) --b;
    return s.substr(a, b-a);
}
bool CityGrid::parseInt(const string& s, int& value, int minV, int maxV) {
    if (s.empty() || s.size() > 9) return false;
    long long v = 0;
    for (char c : s) { if (c < '0' || c > '9') return false; v = v*10 + (c-'0'); if (v > maxV) return false; }
    if (v < minV) return false;
    value = (int)v; return true;
}
bool CityGrid::validType(const string& s) {
    return s=="HOSPITAL" || s=="FIRE" || s=="POLICE" || s=="DEPOT" || s=="PLAIN";
}
bool CityGrid::validCategory(const string& s) {
    return s=="MEDICAL" || s=="FIRE" || s=="CRIME";
}
int CityGrid::split(const string& line, char delim, string* out, int maxParts) {
    int n = 0; size_t start = 0;
    while (true) {
        size_t p = line.find(delim, start);
        if (n < maxParts) out[n] = trim(line.substr(start, p == string::npos ? string::npos : p-start));
        ++n;
        if (p == string::npos) break;
        start = p + 1;
    }
    return n;
}
void CityGrid::printJunction(const Junction& j, void*) {
    cout << "JUNCTION " << j.id << " " << j.name << " " << j.type << "\n";
}
void CityGrid::printIncident(Incident* const& i, void*) {
    if (i) cout << "INCIDENT " << i->id << " junction=" << i->junctionID
        << " category=" << i->category << " severity=" << i->severity
        << " time=" << i->timestamp << " status=" << i->status << "\n";
}
void CityGrid::printJunctionKey(const int& id, void* ctx) {
    int* first = (int*)ctx;
    cout << " " << id; *first = 0;
}
void CityGrid::printIncidentKey(const int& id, void* ctx) {
    int* first = (int*)ctx;
    cout << " " << id; *first = 0;
}
void CityGrid::loadJunctions(const string& filename) {
    ifstream in(filename.c_str());
    string line; int lineNo=0, accepted=0, rejected=0;
    while (getline(in,line)) {
        ++lineNo; if (!line.empty() && line.back()=='\r') line.pop_back();
        if (trim(line).empty()) continue;
        string f[4]; int n=split(line,'|',f,4); string reason;
        int id=0;
        if (n!=3) reason="wrong field count";
        else if (!parseInt(f[0],id,1,999999999)) reason="invalid junction ID";
        else if (f[1].empty()) reason="empty name";
        else if (!validType(f[2])) reason="invalid type";
        else if (junctions.find(id)) reason="duplicate junction ID";
        if (!reason.empty()) { cout<<"ERROR "<<filename<<":"<<lineNo<<": "<<reason<<"\n"; ++rejected; }
        else { Junction j(id,f[1],f[2]); j.vertexIndex = graph.addVertex(id); junctions.insert(id,j); ++accepted; }
    }
    cout<<"LOAD "<<filename<<": "<<accepted<<" accepted, "<<rejected<<" rejected\n";
}
void CityGrid::loadIncidents(const string& filename) {
    ifstream in(filename.c_str());
    string line; int lineNo=0, accepted=0, rejected=0;
    while (getline(in,line)) {
        ++lineNo; if (!line.empty() && line.back()=='\r') line.pop_back();
        if (trim(line).empty()) continue;
        string f[6]; int n=split(line,'|',f,6); string reason;
        int id=0,jid=0,sev=0,tm=0;
        if (n!=5) reason="wrong field count";
        else if (!parseInt(f[0],id,1,999999999)) reason="invalid incident ID";
        else if (!parseInt(f[1],jid,1,999999999)) reason="invalid junction ID";
        else if (!validCategory(f[2])) reason="invalid category";
        else if (!parseInt(f[3],sev,1,5)) reason="invalid severity";
        else if (!parseInt(f[4],tm,0,999999999)) reason="invalid timestamp";
        else if (incidentIndex.find(id)) reason="duplicate incident ID";
        else if (!junctions.find(jid)) reason="junction "+to_string(jid)+" not found";
        if (!reason.empty()) { cout<<"ERROR "<<filename<<":"<<lineNo<<": "<<reason<<"\n"; ++rejected; }
        else {
            Incident* p = new Incident(id,jid,f[2],sev,tm);
            incidents.insert(id,p); incidentIndex.insert(id,p); ++accepted;
        }
    }
    cout<<"LOAD "<<filename<<": "<<accepted<<" accepted, "<<rejected<<" rejected\n";
}
void CityGrid::loadRoads(const string& filename) {
    ifstream in(filename.c_str());
    string line; int lineNo = 0, accepted = 0, rejected = 0;
    while (getline(in, line)) {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (trim(line).empty()) continue;
        string f[3]; int n = split(line, '|', f, 3);
        string reason; int a = 0, b = 0;
        if (n != 2) reason = "wrong field count";
        else if (!parseInt(f[0], a, 1, 999999999)) reason = "invalid junction ID";
        else if (!parseInt(f[1], b, 1, 999999999)) reason = "invalid junction ID";
        else if (a == b) reason = "same junction";
        else if (!junctions.find(a)) reason = "junction " + to_string(a) + " not found";
        else if (!junctions.find(b)) reason = "junction " + to_string(b) + " not found";
        else {
            int ai = junctions.find(a)->vertexIndex;
            int bi = junctions.find(b)->vertexIndex;
            if (graph.hasRoad(ai, bi)) reason = "duplicate road";
            else { graph.addRoad(ai, bi); ++accepted; }
        }
        if (!reason.empty()) {
            cout << "ERROR " << filename << ":" << lineNo << ": " << reason << "\n";
            ++rejected;
        }
    }
    cout << "LOAD " << filename << ": " << accepted << " accepted, " << rejected << " rejected\n";
}

void CityGrid::closeIncident(Incident* p) {
    if (!p) return;
    if (p->status=="PENDING") pending.removeByID(p->id);
    incidentIndex.erase(p->id);
    incidents.erase(p->id);
    // BST owns and deletes the Incident object during erase.
}
void CityGrid::executeCommand(const string& raw, int lineNo) {
    istringstream ss(raw); string cmd; ss>>cmd;
    string a[6]; int n=0; while (n<6 && ss>>a[n]) ++n;
    string extra; bool tooMany = static_cast<bool>(ss>>extra);
    auto error=[&](const string& msg){ cout<<"ERROR line "<<lineNo<<": "<<msg<<"\n"; };
    auto countCheck=[&](int expected){ if(n!=expected || tooMany){ error("wrong argument count"); return false;} return true; };
    auto getId=[&](const string& s,int& v,const string& why){ if(!parseInt(s,v,1,999999999)){error(why);return false;}return true; };

    const char* known[]={"CITY_ADD","CITY_FIND","CITY_LIST","CITY_PREORDER","INC_REPORT","INC_FIND","INC_LIST","INC_PREORDER","INC_CLOSE","REQUEST","PRIORITY_NEXT","PRIORITY_SERVE","PRIORITY_COUNT","HASH_STATS","ROAD_ADD","ROAD_REMOVE","ROAD_LIST","GRAPH_STATS","BFS","DFS","ROUTE","WITHIN","COMPONENTS","CYCLE","NEAREST","DISPATCH_NEXT"};
    bool knownCmd=false; for(const char* k:known) if(cmd==k) knownCmd=true;
    if(!knownCmd){ error("unknown command "+cmd); return; }

    if(cmd=="CITY_ADD"){
        if(!countCheck(3)) return;
        int id; if(!getId(a[0],id,"invalid junction ID")) return;
        if(a[1].find('|')!=string::npos || a[1].empty()){error("invalid name");return;}
        if(!validType(a[2])){error("invalid type");return;}
        if(junctions.find(id)){error("duplicate junction ID");return;}
        Junction j(id,a[1],a[2]); j.vertexIndex = graph.addVertex(id); junctions.insert(id,j); cout<<"JUNCTION ADDED "<<id<<"\n"; return;
    }
    if(cmd=="CITY_FIND"){
        if(!countCheck(1)) return; int id; if(!getId(a[0],id,"invalid junction ID")) return;
        const Junction* j=junctions.find(id); if(!j){error("junction "+to_string(id)+" not found");return;}
        printJunction(*j,NULL); return;
    }
    if(cmd=="CITY_LIST"){
        if(!countCheck(0)) return;
        int count=0; struct Ctx{int* c;}; Ctx c{&count};
        junctions.forEachInOrder([](const Junction&,void* p){++*((Ctx*)p)->c;},&c);
        cout<<"JUNCTIONS "<<count<<"\n"; junctions.forEachInOrder(printJunction,NULL); return;
    }
    if(cmd=="CITY_PREORDER"){
        if(!countCheck(0)) return; int first=1; cout<<"JUNCTION PREORDER";
        junctions.forEachPreOrderKey(printJunctionKey,&first);
        if(first) cout<<" EMPTY"; cout<<"\n"; return;
    }
    if(cmd=="INC_REPORT"){
        if(!countCheck(5)) return;
        int id,jid,sev,tm;
        if(!getId(a[0],id,"invalid incident ID")) return;
        if(!getId(a[1],jid,"invalid junction ID")) return;
        if(!validCategory(a[2])){error("invalid category");return;}
        if(!parseInt(a[3],sev,1,5)){error("invalid severity");return;}
        if(!parseInt(a[4],tm,0,999999999)){error("invalid timestamp");return;}
        if(incidentIndex.find(id)){error("duplicate incident ID");return;}
        if(!junctions.find(jid)){error("junction "+to_string(jid)+" not found");return;}
        Incident* p=new Incident(id,jid,a[2],sev,tm);
        incidents.insert(id,p); incidentIndex.insert(id,p);
        cout<<"INCIDENT REPORTED "<<id<<"\n"; return;
    }
    if(cmd=="INC_FIND"){
        if(!countCheck(1)) return; int id; if(!getId(a[0],id,"invalid incident ID")) return;
        Incident** p=incidentIndex.find(id); if(!p){error("incident "+to_string(id)+" not found");return;}
        printIncident(*p,NULL); return;
    }
    if(cmd=="INC_LIST"){
        if(!countCheck(0)) return;
        int count=0; struct Ctx{int* c;}; Ctx c{&count};
        incidents.forEachInOrder([](Incident* const&,void* p){++*((Ctx*)p)->c;},&c);
        cout<<"INCIDENTS "<<count<<"\n"; incidents.forEachInOrder(printIncident,NULL); return;
    }
    if(cmd=="INC_PREORDER"){
        if(!countCheck(0)) return; int first=1; cout<<"INCIDENT PREORDER";
        incidents.forEachPreOrderKey(printIncidentKey,&first);
        if(first) cout<<" EMPTY"; cout<<"\n"; return;
    }
    if(cmd=="INC_CLOSE"){
        if(!countCheck(1)) return; int id; if(!getId(a[0],id,"invalid incident ID")) return;
        Incident** p=incidentIndex.find(id); if(!p){error("incident "+to_string(id)+" not found");return;}
        closeIncident(*p); cout<<"INCIDENT CLOSED "<<id<<"\n"; return;
    }
    if(cmd=="REQUEST"){
        if(!countCheck(1)) return; int id; if(!getId(a[0],id,"invalid incident ID")) return;
        Incident** p=incidentIndex.find(id); if(!p){error("incident "+to_string(id)+" not found");return;}
        if((*p)->status=="PENDING"){error("incident "+to_string(id)+" is already PENDING");return;}
        (*p)->status="PENDING"; pending.insert(*p); cout<<"INCIDENT PENDING "<<id<<"\n"; return;
    }
    if(cmd=="PRIORITY_NEXT"){
        if(!countCheck(0)) return; Incident* p=pending.peek();
        if(!p) cout<<"NO PENDING INCIDENTS\n"; else printIncident(p,NULL); return;
    }
    if(cmd=="PRIORITY_SERVE"){
        if(!countCheck(0)) return; Incident* p=pending.extractMax();
        if(!p){cout<<"NO PENDING INCIDENTS\n";return;}
        int id=p->id; incidentIndex.erase(id); incidents.erase(id);
        cout<<"INCIDENT SERVED "<<id<<"\n"; return;
    }
    if(cmd=="PRIORITY_COUNT"){
        if(!countCheck(0)) return; cout<<"PENDING "<<pending.size()<<"\n"; return;
    }
    if(cmd=="HASH_STATS"){
        if(!countCheck(0)) return;
        cout<<"HASH capacity="<<incidentIndex.getCapacity()<<" size="<<incidentIndex.size()<<"\n"; return;
    }

    if (cmd == "GRAPH_STATS") {
        if (!countCheck(0)) return;
        cout << "GRAPH vertices=" << graph.getVertexCount() << " roads=" << graph.getRoadCount() << "\n";
        return;
    }
    if (cmd == "CYCLE") {
        if (!countCheck(0)) return;
        cout << (graph.hasCycle() ? "CYCLE YES\n" : "CYCLE NO\n");
        return;
    }
    if (cmd == "COMPONENTS") {
        if (!countCheck(0)) return;
        struct MemberNode { int id; MemberNode* next; MemberNode(int value) : id(value), next(NULL) {} };
        struct Context {
            int* labels;
            MemberNode** heads;
            MemberNode** tails;
            int* order;
            int orderCount;
        };
        int v = graph.getVertexCount();
        int* labels = new int[v > 0 ? v : 1];
        int total = graph.components(labels);
        MemberNode** heads = new MemberNode*[total > 0 ? total : 1];
        MemberNode** tails = new MemberNode*[total > 0 ? total : 1];
        int* order = new int[total > 0 ? total : 1];
        for (int i = 0; i < total; ++i) { heads[i] = NULL; tails[i] = NULL; }
        Context context = { labels, heads, tails, order, 0 };
        junctions.forEachInOrder([](const Junction& j, void* data) {
            Context* c = (Context*)data;
            int label = c->labels[j.vertexIndex];
            if (c->heads[label] == NULL) c->order[c->orderCount++] = label;
            MemberNode* node = new MemberNode(j.id);
            if (c->heads[label] == NULL) c->heads[label] = node;
            else c->tails[label]->next = node;
            c->tails[label] = node;
        }, &context);
        cout << "COMPONENTS " << total << "\n";
        for (int i = 0; i < context.orderCount; ++i) {
            int label = order[i];
            cout << "COMPONENT";
            MemberNode* p = heads[label];
            while (p) { cout << " " << p->id; p = p->next; }
            cout << "\n";
        }
        for (int i = 0; i < total; ++i) {
            MemberNode* p = heads[i];
            while (p) { MemberNode* next = p->next; delete p; p = next; }
        }
        delete[] heads; delete[] tails; delete[] order; delete[] labels;
        return;
    }
    if (cmd == "ROAD_ADD" || cmd == "ROAD_REMOVE") {
        if (!countCheck(2)) return;
        int aId, bId;
        if (!getId(a[0], aId, "invalid junction ID")) return;
        if (!getId(a[1], bId, "invalid junction ID")) return;
        if (aId == bId) { error("same junction"); return; }
        Junction* ja = junctions.find(aId);
        if (!ja) { error("junction " + to_string(aId) + " not found"); return; }
        Junction* jb = junctions.find(bId);
        if (!jb) { error("junction " + to_string(bId) + " not found"); return; }
        int ai = ja->vertexIndex, bi = jb->vertexIndex;
        if (cmd == "ROAD_ADD") {
            if (graph.hasRoad(ai, bi)) { error("duplicate road"); return; }
            graph.addRoad(ai, bi); cout << "ROAD ADDED " << aId << " " << bId << "\n";
        } else {
            if (!graph.removeRoad(ai, bi)) { error("road " + to_string(aId) + " " + to_string(bId) + " not found"); return; }
            cout << "ROAD REMOVED " << aId << " " << bId << "\n";
        }
        return;
    }
    if (cmd == "ROAD_LIST" || cmd == "BFS" || cmd == "DFS") {
        if (!countCheck(1)) return;
        int id;
        if (!getId(a[0], id, "invalid junction ID")) return;
        Junction* j = junctions.find(id);
        if (!j) { error("junction " + to_string(id) + " not found"); return; }
        int v = graph.getVertexCount();
        int* result = new int[v > 0 ? v : 1];
        int count = 0;
        if (cmd == "ROAD_LIST") {
            count = graph.getNeighbours(j->vertexIndex, result);
            cout << "ROADS " << id << ":";
            if (count == 0) cout << " NONE";
            for (int i = 0; i < count; ++i) cout << " " << graph.getID(result[i]);
            cout << "\n";
        } else if (cmd == "DFS") {
            count = graph.dfs(j->vertexIndex, result);
            cout << "DFS " << id << ":";
            for (int i = 0; i < count; ++i) cout << " " << graph.getID(result[i]);
            cout << "\n";
        } else {
            int* hops = new int[v > 0 ? v : 1];
            int* parent = new int[v > 0 ? v : 1];
            count = graph.bfs(j->vertexIndex, result, hops, parent);
            cout << "BFS " << id << ":";
            for (int i = 0; i < count; ++i) cout << " " << graph.getID(result[i]);
            cout << "\n";
            delete[] hops; delete[] parent;
        }
        delete[] result;
        return;
    }
    if (cmd == "ROUTE") {
        if (!countCheck(2)) return;
        int aId, bId;
        if (!getId(a[0], aId, "invalid junction ID")) return;
        if (!getId(a[1], bId, "invalid junction ID")) return;
        Junction* ja = junctions.find(aId); Junction* jb = junctions.find(bId);
        if (!ja) { error("junction " + to_string(aId) + " not found"); return; }
        if (!jb) { error("junction " + to_string(bId) + " not found"); return; }
        int v = graph.getVertexCount();
        int* order = new int[v > 0 ? v : 1]; int* hops = new int[v > 0 ? v : 1]; int* parent = new int[v > 0 ? v : 1];
        graph.bfs(ja->vertexIndex, order, hops, parent);
        int target = jb->vertexIndex;
        if (hops[target] < 0) cout << "ROUTE " << aId << " " << bId << ": UNREACHABLE\n";
        else {
            int* path = new int[v > 0 ? v : 1]; int count = 0;
            for (int x = target; x != -1; x = parent[x]) { path[count++] = x; if (x == ja->vertexIndex) break; }
            cout << "ROUTE " << aId << " " << bId << " hops=" << hops[target] << ":";
            for (int i = count - 1; i >= 0; --i) cout << " " << graph.getID(path[i]);
            cout << "\n"; delete[] path;
        }
        delete[] order; delete[] hops; delete[] parent;
        return;
    }
    if (cmd == "WITHIN") {
        if (!countCheck(2)) return;
        int id, k;
        if (!getId(a[0], id, "invalid junction ID")) return;
        if (!parseInt(a[1], k, 0, 999999999)) { error("invalid hop count"); return; }
        Junction* j = junctions.find(id);
        if (!j) { error("junction " + to_string(id) + " not found"); return; }
        int v = graph.getVertexCount(); int* order = new int[v > 0 ? v : 1];
        int* hops = new int[v > 0 ? v : 1]; int* parent = new int[v > 0 ? v : 1];
        graph.bfs(j->vertexIndex, order, hops, parent);
        struct Context { int* hops; int k; int count; } context = { hops, k, 0 };
        junctions.forEachInOrder([](const Junction& item, void* data) {
            Context* c = (Context*)data;
            if (c->hops[item.vertexIndex] >= 1 && c->hops[item.vertexIndex] <= c->k) ++c->count;
        }, &context);
        cout << "WITHIN " << id << " " << k << ":";
        if (context.count == 0) cout << " NONE";
        else {
            struct PrintContext { int* hops; int k; } pc = { hops, k };
            junctions.forEachInOrder([](const Junction& item, void* data) {
                PrintContext* c = (PrintContext*)data;
                if (c->hops[item.vertexIndex] >= 1 && c->hops[item.vertexIndex] <= c->k) cout << " " << item.id;
            }, &pc);
        }
        cout << "\n";
        delete[] order; delete[] hops; delete[] parent;
        return;
    }
    if (cmd == "NEAREST") {
        if (!countCheck(2)) return;
        int id;
        if (!getId(a[0], id, "invalid junction ID")) return;
        if (!validType(a[1])) { error("invalid type"); return; }
        Junction* start = junctions.find(id);
        if (!start) { error("junction " + to_string(id) + " not found"); return; }
        int v = graph.getVertexCount(); int* order = new int[v > 0 ? v : 1];
        int* hops = new int[v > 0 ? v : 1]; int* parent = new int[v > 0 ? v : 1];
        graph.bfs(start->vertexIndex, order, hops, parent);
        struct BestContext { int* hops; string type; int best; } bestContext = { hops, a[1], -1 };
        junctions.forEachInOrder([](const Junction& candidate, void* data) {
            BestContext* c = (BestContext*)data;
            int index = candidate.vertexIndex;
            if (candidate.type == c->type && c->hops[index] >= 0) {
                if (c->best == -1 || c->hops[index] < c->hops[c->best]) c->best = index;
            }
        }, &bestContext);
        int best = bestContext.best;
        cout << "NEAREST " << id << " " << a[1] << ":";
        if (best == -1) cout << " NONE\n";
        else cout << " " << graph.getID(best) << " hops=" << hops[best] << "\n";
        delete[] order; delete[] hops; delete[] parent;
        return;
    }
    if (cmd == "DISPATCH_NEXT") {
        if (!countCheck(0)) return;
        Incident* incident = pending.peek();
        if (!incident) { cout << "NO PENDING INCIDENTS\n"; return; }
        string type = incident->category == "MEDICAL" ? "HOSPITAL" : (incident->category == "FIRE" ? "FIRE" : "POLICE");
        Junction* start = junctions.find(incident->junctionID);
        int v = graph.getVertexCount(); int* order = new int[v > 0 ? v : 1];
        int* hops = new int[v > 0 ? v : 1]; int* parent = new int[v > 0 ? v : 1];
        graph.bfs(start->vertexIndex, order, hops, parent);
        struct BestContext { int* hops; string type; int best; } bestContext = { hops, type, -1 };
        junctions.forEachInOrder([](const Junction& candidate, void* data) {
            BestContext* c = (BestContext*)data;
            int index = candidate.vertexIndex;
            if (candidate.type == c->type && c->hops[index] >= 0) {
                if (c->best == -1 || c->hops[index] < c->hops[c->best]) c->best = index;
            }
        }, &bestContext);
        int best = bestContext.best;
        if (best == -1) cout << "NO UNIT " << incident->id << " " << type << "\n";
        else {
            int* path = new int[v > 0 ? v : 1]; int count = 0;
            for (int x = best; x != -1; x = parent[x]) { path[count++] = x; if (x == start->vertexIndex) break; }
            cout << "DISPATCHED " << incident->id << " unit=" << graph.getID(best) << " hops=" << hops[best] << " route:";
            for (int i = count - 1; i >= 0; --i) cout << " " << graph.getID(path[i]);
            cout << "\n";
            pending.extractMax(); incidentIndex.erase(incident->id); incidents.erase(incident->id);
            delete[] path;
        }
        delete[] order; delete[] hops; delete[] parent;
        return;
    }
}
void CityGrid::executeScript(const string& filename) {
    ifstream in(filename.c_str()); string line; int lineNo=0;
    while(getline(in,line)){
        ++lineNo; if(!line.empty() && line.back()=='\r') line.pop_back();
        string t=trim(line); if(t.empty() || t[0]=='#') continue;
        cout<<"> "<<t<<"\n"; executeCommand(t,lineNo);
    }
}
void CityGrid::run(const string& jf,const string& inf,const string& rf,const string& sf) {
    loadJunctions(jf); loadIncidents(inf); loadRoads(rf); executeScript(sf);
}
