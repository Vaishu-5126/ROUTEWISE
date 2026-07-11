#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

class Graph
{
private:
    int vertices;
    std::vector<std::vector<std::pair<int,int>>> adj;

public:
    Graph(int v);

    void addEdge(int u,int v,int weight);

    std::vector<int> dijkstra(int source,int destination);

    int getDistance(int source,int destination);
};

#endif