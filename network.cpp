#include "network.hpp"
#include <queue>
#include <limits>
#include <iostream>
#include <algorithm>
void NetworkGraph::addLink(const string& a,const string& b,int c){ 
    adj[a].push_back({b,c}); 
    adj[b].push_back({a,c}); 
}

void NetworkGraph::disableLink(const string& a,const string& b){
    auto erase=[](auto& v,const string& x){ 
        v.erase(remove_if(v.begin(),v.end(),[&](const auto& e){
            return e.first==x;}
        ),v.end()); 
    };
    erase(adj[a],b); 
    erase(adj[b],a);
}

vector<string> NetworkGraph::shortestPath(const string& src,const string& dst) const {
    using P=pair<int,string>; 
    priority_queue<P,vector<P>,greater<P>> pq;
    map<string,int> d; 
    map<string,string> prev;
    for(const auto& kv:adj)d[kv.first]=numeric_limits<int>::max();
    if(!d.count(src)||!d.count(dst)) return {};
    d[src]=0; 
    pq.push({0,src});
    while(!pq.empty()) { 
        auto [cost,u]=pq.top();
        pq.pop(); 
        if(cost!=d[u])continue; 
        if(u==dst)break;
        for(const auto& [v,w]:adj.at(u)) 
        if(d[v]>cost+w){
            d[v]=cost+w;
            prev[v]=u;
            pq.push({d[v],v});
        }
    }
    if(d[dst]==numeric_limits<int>::max())return {};
    vector<string> path; 
    for(string at=dst;;at=prev[at]){
        path.push_back(at);
        if(at==src)break;
        if(!prev.count(at))return {};}
    reverse(path.begin(),path.end()); 
    return path;
}

int NetworkGraph::pathCost(const vector<string>& p) const { 
    int sum=0; 
    for(size_t i=1;i<p.size();++i){
        bool found=false;
        for(auto [v,w]:adj.at(p[i-1]))
            if(v==p[i]){
                sum+=w;
                found=true;
                break;
            }
        if(!found) return -1;
    }
    return sum;
}
void NetworkGraph::displayLinks() const { 
    for(const auto& [u,edges]:adj) 
    for(const auto& [v,w]:edges) if(u<v) cout<<"  "<<u<<" -- "<<v<<"  cost "<<w<<"\n"; 
}
