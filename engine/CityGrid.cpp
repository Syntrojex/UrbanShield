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
        else { junctions.insert(id,Junction(id,f[1],f[2])); ++accepted; }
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

    const char* known[]={"CITY_ADD","CITY_FIND","CITY_LIST","CITY_PREORDER","INC_REPORT","INC_FIND","INC_LIST","INC_PREORDER","INC_CLOSE","REQUEST","PRIORITY_NEXT","PRIORITY_SERVE","PRIORITY_COUNT","HASH_STATS"};
    bool knownCmd=false; for(const char* k:known) if(cmd==k) knownCmd=true;
    if(!knownCmd){ error("unknown command "+cmd); return; }

    if(cmd=="CITY_ADD"){
        if(!countCheck(3)) return;
        int id; if(!getId(a[0],id,"invalid junction ID")) return;
        if(a[1].find('|')!=string::npos || a[1].empty()){error("invalid name");return;}
        if(!validType(a[2])){error("invalid type");return;}
        if(junctions.find(id)){error("duplicate junction ID");return;}
        junctions.insert(id,Junction(id,a[1],a[2])); cout<<"JUNCTION ADDED "<<id<<"\n"; return;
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
}
void CityGrid::executeScript(const string& filename) {
    ifstream in(filename.c_str()); string line; int lineNo=0;
    while(getline(in,line)){
        ++lineNo; if(!line.empty() && line.back()=='\r') line.pop_back();
        string t=trim(line); if(t.empty() || t[0]=='#') continue;
        cout<<"> "<<t<<"\n"; executeCommand(t,lineNo);
    }
}
void CityGrid::run(const string& jf,const string& inf,const string& sf) {
    loadJunctions(jf); loadIncidents(inf); executeScript(sf);
}
