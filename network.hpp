#ifndef NETWORK_HPP
#define NETWORK_HPP
#include <string>
#include <vector>
#include <map>
#include <utility>
using namespace std;

class NetworkGraph {
    map<string, vector<pair<string,int>>> adj;
public:
    void addLink(const string&, const string&, int);
    void disableLink(const string&, const string&);
    vector<string> shortestPath(const string&, const string&) const;
    int pathCost(const vector<string>&) const;
    void displayLinks() const;
};
#endif
