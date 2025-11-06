#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int weight;
};

class Graph {
    int V;
    vector<vector<Edge>> adj;
public:
    Graph(int v) { V = v; adj.resize(V); }
    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    void dijkstra(int src) {
        vector<int> dist(V, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            for (auto e : adj[u]) {
                if (dist[e.to] > dist[u] + e.weight) {
                    dist[e.to] = dist[u] + e.weight;
                    pq.push({dist[e.to], e.to});
                }
            }
        }
        cout << "Vertex\tDistance from Source\n";
        for (int i = 0; i < V; i++)
            cout << i << "\t" << dist[i] << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of cities: ";
    cin >> V;
    Graph g(V);
    cout << "Enter number of roads: ";
    cin >> E;
    cout << "Enter roads (city1 city2 distance):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }
    int src;
    cout << "Enter source city: ";
    cin >> src;
    g.dijkstra(src);
    return 0;
}

