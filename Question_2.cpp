#include <iostream>
#include <vector>
#include <limits>
#include <sstream>

using namespace std;

struct Edge {
    int u;
    int v;
    int w;
};

int main() {
    int V, E;
    string line;

    cout << "Enter number of vertices and edges: ";
    if (!getline(cin, line)) {
        return 0;
    }
    {
        istringstream ss(line);
        if (!(ss >> V >> E) || V < 0 || E < 0) {
            cerr << "Invalid input. Please enter two non-negative integers for V and E." << endl;
            return 0;
        }
    }

    vector<Edge> edges;
    edges.reserve(E);
    for (int i = 0; i < E; i++) {
        Edge e;
        while (true) {
            cout << "Enter edge " << i + 1 << " (u v w): ";
            if (!getline(cin, line)) {
                return 0;
            }
            istringstream ss(line);
            if (ss >> e.u >> e.v >> e.w) {
                edges.push_back(e);
                break;
            }
            cout << "Invalid edge format. Please enter three integers separated by spaces." << endl;
        }
    }

    int source = 0;
    cout << "Enter source vertex (0-based, leave empty for 0): ";
    if (getline(cin, line) && !line.empty()) {
        istringstream ss(line);
        if (!(ss >> source)) {
            cerr << "Invalid source. Defaulting to 0." << endl;
            source = 0;
        }
    }

    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> dist(V, INF);
    dist[source] = 0;

    for (int i = 0; i < V - 1; i++) {
        bool updated = false;
        for (const Edge &e : edges) {
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
            }
        }
        if (!updated) {
            break;
        }
    }

    bool negativeCycle = false;
    for (const Edge &e : edges) {
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
            negativeCycle = true;
            break;
        }
    }

    if (negativeCycle) {
        cout << "Negative weight cycle detected" << endl;
    } else {
        for (int i = 0; i < V; i++) {
            if (dist[i] == INF) {
                cout << "INF";
            } else {
                cout << dist[i];
            }
            if (i + 1 < V) {
                cout << " ";
            }
        }
        cout << endl;
    }

    return 0;
}
