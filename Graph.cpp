#include "Graph.h"
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;
Graph::Graph(int v){vertices=v;adj.resize(v);}
void Graph::addEdge(int u,int v,int w){adj[u].push_back({v,w});adj[v].push_back({u,w});}
vector<int> Graph::dijkstra(int s,int d){
 vector<int> dist(vertices,INT_MAX),par(vertices,-1);
 priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
 dist[s]=0;pq.push({0,s});
 while(!pq.empty()){
  auto [cd,u]=pq.top();pq.pop(); if(cd!=dist[u]) continue;
  for(auto &e:adj[u]) if(dist[u]!=INT_MAX && dist[u]+e.second<dist[e.first]){
    dist[e.first]=dist[u]+e.second; par[e.first]=u; pq.push({dist[e.first],e.first});
  }
 }
 vector<int> p; if(dist[d]==INT_MAX) return p;
 for(int v=d;v!=-1;v=par[v]) p.push_back(v);
 reverse(p.begin(),p.end()); return p;
}
int Graph::getDistance(int s,int d){
 vector<int> dist(vertices,INT_MAX);
 priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
 dist[s]=0;pq.push({0,s});
 while(!pq.empty()){
  auto [cd,u]=pq.top();pq.pop(); if(cd!=dist[u]) continue;
  for(auto &e:adj[u]) if(dist[u]!=INT_MAX && dist[u]+e.second<dist[e.first]){
    dist[e.first]=dist[u]+e.second; pq.push({dist[e.first],e.first});
  }
 }
 return dist[d];
}
