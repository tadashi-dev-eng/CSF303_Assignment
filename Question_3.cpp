#include <iostream>
#include <vector>
#include <limits>
#include <sstream>

using namespace std;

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

	const long long INF = numeric_limits<long long>::max() / 4;
	vector<vector<long long>> dist(V, vector<long long>(V, INF));

	for (int i = 0; i < V; i++) {
		dist[i][i] = 0;
	}

	for (int i = 0; i < E; i++) {
		int u, v, w;
		while (true) {
			cout << "Enter edge " << i + 1 << " (u v w): ";
			if (!getline(cin, line)) {
				return 0;
			}

			istringstream ss(line);
			if (!(ss >> u >> v >> w)) {
				cout << "Invalid edge format. Please enter three integers separated by spaces." << endl;
				continue;
			}

			if (u < 0 || u >= V || v < 0 || v >= V) {
				cout << "Invalid vertex index. Vertices must be in range [0, " << (V - 1) << "]." << endl;
				continue;
			}

			// If multiple edges exist, keep the smallest weight.
			if (w < dist[u][v]) {
				dist[u][v] = w;
			}
			break;
		}
	}

	for (int k = 0; k < V; k++) {
		for (int i = 0; i < V; i++) {
			if (dist[i][k] == INF) {
				continue;
			}
			for (int j = 0; j < V; j++) {
				if (dist[k][j] == INF) {
					continue;
				}
				long long throughK = dist[i][k] + dist[k][j];
				if (throughK < dist[i][j]) {
					dist[i][j] = throughK;
				}
			}
		}
	}

	bool hasNegativeCycle = false;
	for (int i = 0; i < V; i++) {
		if (dist[i][i] < 0) {
			hasNegativeCycle = true;
			break;
		}
	}

	if (hasNegativeCycle) {
		cout << "Negative weight cycle detected" << endl;
	} else {
		cout << "No negative weight cycle detected" << endl;
	}

	cout << "Final distance matrix:" << endl;
	for (int i = 0; i < V; i++) {
		for (int j = 0; j < V; j++) {
			if (dist[i][j] == INF) {
				cout << "INF";
			} else {
				cout << dist[i][j];
			}

			if (j + 1 < V) {
				cout << " ";
			}
		}
		cout << endl;
	}

	return 0;
}
