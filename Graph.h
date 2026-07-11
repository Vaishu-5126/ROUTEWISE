#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
class Graph{
 int vertices;
 std::vector<std::vector<std::pair<int,int>>> adj;
public:
 Graph(int v);
 void addEdge(int u,int v,int w);
 std::vector<int> dijkstra(int s,int d);
 int getDistance(int s,int d);
};
#endif
