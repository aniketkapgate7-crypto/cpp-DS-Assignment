#include <iostream>
using namespace std;

const int MAXV = 20;
const int MAXE = 100;
const int INF = 1000000;

struct FlightEdge {
    int src, dest, cost;
};

class AirlineNetwork {
    int V, E;
    int adj[MAXV][MAXV];
    FlightEdge edges[MAXE];

    int findParent(int parent[], int i) {
        if (parent[i] == i) return i;
        return parent[i] = findParent(parent, parent[i]);
    }

    void unionSets(int parent[], int x, int y) {
        int xroot = findParent(parent, x);
        int yroot = findParent(parent, y);
        parent[xroot] = yroot;
    }

public:
    AirlineNetwork(int vertices) {
        V = vertices;
        E = 0;
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                adj[i][j] = (i == j) ? 0 : INF;
    }

    void addFlight(int u, int v, int cost) {
        adj[u][v] = cost;
        adj[v][u] = cost;
        edges[E].src = u;
        edges[E].dest = v;
        edges[E].cost = cost;
        E++;
    }

    void exploreAirports(int start) {
        bool visited[MAXV] = {false};
        int q[MAXV], front = 0, rear = 0;
        visited[start] = true;
        q[rear++] = start;
        cout << "Connected Airports (BFS from Airport " << start << "): ";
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

    void shortestFlightRoute(int src, int dest) {
        int dist[MAXV], parent[MAXV];
        bool visited[MAXV] = {false};
        for (int i = 0; i < V; i++) { dist[i] = INF; parent[i] = -1; }
        dist[src] = 0;

        for (int c = 0; c < V - 1; c++) {
            int minDist = INF, u = -1;
            for (int v = 0; v < V; v++)
                if (!visited[v] && dist[v] < minDist) { minDist = dist[v]; u = v; }
            if (u == -1) break;
            visited[u] = true;

            for (int v = 0; v < V; v++) {
                if (!visited[v] && adj[u][v] != INF && dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }

        if (dist[dest] == INF) {
            cout << "No route available.\n";
            return;
        }
        cout << "Shortest Flight Cost (" << src << " -> " << dest << "): " << dist[dest] << " | Route: ";
        int path[MAXV], len = 0, curr = dest;
        while (curr != -1) { path[len++] = curr; curr = parent[curr]; }
        for (int i = len - 1; i >= 0; i--) cout << path[i] << (i > 0 ? " -> " : "\n");
    }

    void kruskalMST() {
        // Sort edges by cost (Bubble sort)
        for (int i = 0; i < E - 1; i++) {
            for (int j = 0; j < E - i - 1; j++) {
                if (edges[j].cost > edges[j + 1].cost) {
                    FlightEdge temp = edges[j];
                    edges[j] = edges[j + 1];
                    edges[j + 1] = temp;
                }
            }
        }

        int parent[MAXV];
        for (int i = 0; i < V; i++) parent[i] = i;

        int totalCost = 0, edgesUsed = 0;
        cout << "Minimum-Cost Flight Network (Kruskal's MST):\n";
        for (int i = 0; i < E && edgesUsed < V - 1; i++) {
            int x = findParent(parent, edges[i].src);
            int y = findParent(parent, edges[i].dest);
            if (x != y) {
                cout << "Airport " << edges[i].src << " <-> Airport " << edges[i].dest
                     << " (Cost: " << edges[i].cost << ")\n";
                totalCost += edges[i].cost;
                unionSets(parent, x, y);
                edgesUsed++;
            }
        }
        cout << "Total Airline Network Cost: " << totalCost << "\n";
    }
};

int main() {
    int V, E, u, v, cost, ch;
    cout << "Enter number of airports and flight connections: ";
    cin >> V >> E;
    AirlineNetwork airline(V);
    for (int i = 0; i < E; i++) {
        cout << "Enter flight (airport1 airport2 cost): ";
        cin >> u >> v >> cost;
        airline.addFlight(u, v, cost);
    }

    while (true) {
        cout << "\n1. Explore Connected Airports  2. Shortest Flight Route  3. Minimum-Cost Flight Network  4. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Start airport: "; cin >> u;
            airline.exploreAirports(u);
        } else if (ch == 2) {
            cout << "Source and destination airports: "; cin >> u >> v;
            airline.shortestFlightRoute(u, v);
        } else if (ch == 3) {
            airline.kruskalMST();
        } else break;
    }
    return 0;
}