#include <iostream>
using namespace std;

const int MAXV = 20;
const int INF = 1000000;

class CityGraph {
    int V;
    int adj[MAXV][MAXV];
public:
    CityGraph(int vertices) {
        V = vertices;
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                adj[i][j] = (i == j) ? 0 : INF;
    }

    void addRoad(int u, int v, int cost) {
        adj[u][v] = cost;
        adj[v][u] = cost;
    }

    void BFS(int start) {
        bool visited[MAXV] = {false};
        int q[MAXV], front = 0, rear = 0;
        visited[start] = true;
        q[rear++] = start;
        cout << "BFS Road Exploration from " << start << ": ";
        while (front < rear) {
            int u = q[front++];
            cout << u << " ";
            for (int v = 0; v < V; v++) {
                if (adj[u][v] != INF && u != v && !visited[v]) {
                    visited[v] = true;
                    q[rear++] = v;
                }
            }
        }
        cout << "\n";
    }

    void DFSUtil(int u, bool visited[]) {
        visited[u] = true;
        cout << u << " ";
        for (int v = 0; v < V; v++) {
            if (adj[u][v] != INF && u != v && !visited[v])
                DFSUtil(v, visited);
        }
    }

    void DFS(int start) {
        bool visited[MAXV] = {false};
        cout << "DFS Road Exploration from " << start << ": ";
        DFSUtil(start, visited);
        cout << "\n";
    }

    void dijkstra(int src, int dest) {
        int dist[MAXV], parent[MAXV];
        bool sptSet[MAXV] = {false};
        for (int i = 0; i < V; i++) { dist[i] = INF; parent[i] = -1; }
        dist[src] = 0;

        for (int count = 0; count < V - 1; count++) {
            int minVal = INF, u = -1;
            for (int v = 0; v < V; v++)
                if (!sptSet[v] && dist[v] <= minVal) { minVal = dist[v]; u = v; }
            if (u == -1) break;
            sptSet[u] = true;

            for (int v = 0; v < V; v++) {
                if (!sptSet[v] && adj[u][v] != INF && dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }

        if (dist[dest] == INF) {
            cout << "No road path exists between " << src << " and " << dest << ".\n";
            return;
        }
        cout << "Shortest Distance (" << src << " -> " << dest << "): " << dist[dest] << " km | Path: ";
        int path[MAXV], len = 0, curr = dest;
        while (curr != -1) { path[len++] = curr; curr = parent[curr]; }
        for (int i = len - 1; i >= 0; i--) cout << path[i] << (i > 0 ? " -> " : "\n");
    }

    void primMST() {
        int parent[MAXV], key[MAXV];
        bool inMST[MAXV] = {false};
        for (int i = 0; i < V; i++) { key[i] = INF; parent[i] = -1; }
        key[0] = 0;

        for (int count = 0; count < V - 1; count++) {
            int minKey = INF, u = -1;
            for (int v = 0; v < V; v++)
                if (!inMST[v] && key[v] < minKey) { minKey = key[v]; u = v; }
            if (u == -1) break;
            inMST[u] = true;

            for (int v = 0; v < V; v++) {
                if (adj[u][v] != INF && !inMST[v] && adj[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = adj[u][v];
                }
            }
        }

        int totalCost = 0;
        cout << "Minimum-Cost Road Network (Prim's MST):\n";
        for (int i = 1; i < V; i++) {
            if (parent[i] != -1) {
                cout << "Location " << parent[i] << " - Location " << i << " (Cost: " << adj[i][parent[i]] << ")\n";
                totalCost += adj[i][parent[i]];
            }
        }
        cout << "Total Network Cost: " << totalCost << "\n";
    }
};

int main() {
    int V, E, u, v, w, ch;
    cout << "Enter number of city locations and roads: ";
    cin >> V >> E;
    CityGraph city(V);
    for (int i = 0; i < E; i++) {
        cout << "Enter road (u v distance): ";
        cin >> u >> v >> w;
        city.addRoad(u, v, w);
    }

    while (true) {
        cout << "\n1. BFS & DFS  2. Shortest Path (Dijkstra)  3. Minimum-Cost Network (Prim's MST)  4. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter start location: "; cin >> u;
            city.BFS(u); city.DFS(u);
        } else if (ch == 2) {
            cout << "Enter source and destination: "; cin >> u >> v;
            city.dijkstra(u, v);
        } else if (ch == 3) {
            city.primMST();
        } else break;
    }
    return 0;
}