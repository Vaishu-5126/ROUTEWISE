#include "Graph.h"

#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

Graph::Graph(int v)
{
    vertices=v;
    adj.resize(v);
}

void Graph::addEdge(int u,int v,int w)
{
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
}

vector<int> Graph::dijkstra(int source,int destination)
{
    vector<int> dist(vertices,INT_MAX);
    vector<int> parent(vertices,-1);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    dist[source]=0;

    pq.push({0,source});

    while(!pq.empty())
    {
        int node=pq.top().second;
        pq.pop();

        for(auto edge:adj[node])
        {
            int next=edge.first;
            int wt=edge.second;

            if(dist[node]+wt<dist[next])
            {
                dist[next]=dist[node]+wt;
                parent[next]=node;

                pq.push({dist[next],next});
            }
        }
    }

    vector<int> path;

    for(int v=destination;v!=-1;v=parent[v])
        path.push_back(v);

    reverse(path.begin(),path.end());

    return path;
}

int Graph::getDistance(int source,int destination)
{
    vector<int> dist(vertices,INT_MAX);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    dist[source]=0;

    pq.push({0,source});

    while(!pq.empty())
    {
        int node=pq.top().second;
        pq.pop();

        for(auto edge:adj[node])
        {
            int next=edge.first;
            int wt=edge.second;

            if(dist[node]+wt<dist[next])
            {
                dist[next]=dist[node]+wt;
                pq.push({dist[next],next});
            }
        }
    }

    return dist[destination];
}