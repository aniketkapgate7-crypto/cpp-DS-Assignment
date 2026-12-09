#include <iostream>
using namespace std;

const int MAXV = 20;
const int INF = 1000000;

class CourierNetwork {
    int V;
    int adj[MAXV][MAXV];
public:
    CourierNetwork(int vertices) {
        V = vertices;
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                adj[i][j] = (i == j) ? 0 : INF;
    }

    void addRoute(int u, int v, int weight) {
        adj[u][v] = weight;
        adj[v][u] = weight;
    }

    void findReachableCenters(int warehouse) {
        bool visited[MAXV] = {false};
        int stack[MAXV], top = -1;
        stack[++top] = warehouse;
        visited[warehouse] = true;

        cout << "Reachable Delivery Centers from Warehouse " << warehouse << ": ";
        while (top >= 0) {
            int curr = stack[top--];
            cout << curr << " ";
            for (int v = V - 1; v >= 0; v--) {
                if (adj[curr][v] != INF && curr != v && !visited[v]) {
                    visited[v] = true;
                    stack[++top] = v;
                }
            }
        }
        cout << "\n";
    }

    void shortestDeliveryRoute(int warehouse, int center) {
        int dist[MAXV], prev[MAXV];
        bool done[MAXV] = {false};
        for (int i = 0; i < V; i++) { dist[i] = INF; prev[i] = -1; }
        dist[warehouse] = 0;

        for (int i = 0; i < V - 1; i++) {
            int best = INF, u = -1;
            for (int v = 0; v < V; v++)
                if (!done[v] && dist[v] < best) { best = dist[v]; u = v; }
            if (u == -1) break;
            done[u] = true;

            for (int v = 0; v < V; v++) {
                if (!done[v] && adj[u][v] != INF && dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    prev[v] = u;
                }
            }
        }

        if (dist[center] == INF) {
            cout << "Delivery center unreachable.\n";
            return;
        }
        cout << "Optimal Delivery Distance (" << warehouse << " -> " << center << "): " << dist[center] << " | Stops: ";
        int route[MAXV], count = 0, curr = center;
        while (curr != -1) { route[count++] = curr; curr = prev[curr]; }
        for (int i = count - 1; i >= 0; i--) cout << route[i] << (i > 0 ? " -> " : "\n");
    }

    void minCostTransportNetwork() {
        int parent[MAXV], key[MAXV];
        bool mstSet[MAXV] = {false};
        for (int i = 0; i < V; i++) { key[i] = INF; parent[i] = -1; }
        key[0] = 0;

        for (int count = 0; count < V - 1; count++) {
            int minVal = INF, u = -1;
            for (int v = 0; v < V; v++)
                if (!mstSet[v] && key[v] < minVal) { minVal = key[v]; u = v; }
            if (u == -1) break;
            mstSet[u] = true;

            for (int v = 0; v < V; v++) {
                if (adj[u][v] != INF && !mstSet[v] && adj[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = adj[u][v];
                }
            }
        }

        int total = 0;
        cout << "Minimum-Cost Courier Transportation Network:\n";
        for (int i = 1; i < V; i++) {
            if (parent[i] != -1) {
                cout << "Hub " << parent[i] << " -- Hub " << i << " (Transport Cost: " << adj[i][parent[i]] << ")\n";
                total += adj[i][parent[i]];
            }
        }
        cout << "Total Transportation Network Cost: " << total << "\n";
    }
};

int main() {
    int V, E, u, v, w, ch;
    cout << "Enter number of hubs/centers and transport routes: ";
    cin >> V >> E;
    CourierNetwork courier(V);
    for (int i = 0; i < E; i++) {
        cout << "Enter route (hub1 hub2 cost): ";
        cin >> u >> v >> w;
        courier.addRoute(u, v, w);
    }

    while (true) {
        cout << "\n1. Identify Reachable Centers  2. Shortest Delivery Route  3. Minimum-Cost Network  4. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter starting warehouse: "; cin >> u;
            courier.findReachableCenters(u);
        } else if (ch == 2) {
            cout << "Enter warehouse and delivery center: "; cin >> u >> v;
            courier.shortestDeliveryRoute(u, v);
        } else if (ch == 3) {
            courier.minCostTransportNetwork();
        } else break;
    }
    return 0;
}