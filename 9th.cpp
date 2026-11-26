#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
using namespace std;

vector<string> LANDMARKS = {
    "Park", "Hospital", "School", "Market",
    "Library", "Bus Stand", "Temple", "Museum"
};

vector<pair<string, string>> EDGES = {
    {"Park", "School"},
    {"Park", "Temple"},
    {"School", "Hospital"},
    {"School", "Library"},
    {"Hospital", "Market"},
    {"Market", "Bus Stand"},
    {"Library", "Museum"},
    {"Temple", "Museum"},
    {"Bus Stand", "Museum"}
};

map<string, int> INDEX;
int N = 8;

// Build Adjacency Matrix
vector<vector<int>> buildAdjacencyMatrix() {
    vector<vector<int>> matrix(N, vector<int>(N, 0));

    for (auto edge : EDGES) {
        int i = INDEX[edge.first];
        int j = INDEX[edge.second];

        matrix[i][j] = 1;
        matrix[j][i] = 1;
    }

    return matrix;
}

// Build Adjacency List
map<string, vector<string>> buildAdjacencyList() {
    map<string, vector<string>> adj;

    for (string name : LANDMARKS)
        adj[name] = {};

    for (auto edge : EDGES) {
        adj[edge.first].push_back(edge.second);
        adj[edge.second].push_back(edge.first);
    }

    return adj;
}

// Print Adjacency Matrix
void printAdjacencyMatrix(vector<vector<int>> matrix) {
    cout << "Adjacency Matrix:\n";

    cout << "             ";
    for (int i = 0; i < N; i++)
        cout << i << "  ";

    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << LANDMARKS[i];

        for (int j = 0; j < N; j++)
            cout << "  " << matrix[i][j];

        cout << endl;
    }

    cout << endl;
}

// Print Adjacency List
void printAdjacencyList(map<string, vector<string>> adj) {
    cout << "Adjacency List:\n";

    for (string name : LANDMARKS) {
        cout << name << " -> ";

        for (string neighbour : adj[name])
            cout << neighbour << ", ";

        cout << endl;
    }

    cout << endl;
}

// DFS using Adjacency Matrix
void dfs(int u, vector<vector<int>>& matrix,
         vector<bool>& visited, vector<string>& order) {

    visited[u] = true;
    order.push_back(LANDMARKS[u]);

    for (int v = 0; v < N; v++) {
        if (matrix[u][v] == 1 && !visited[v]) {
            dfs(v, matrix, visited, order);
        }
    }
}

// BFS using Adjacency List
vector<string> bfs(map<string, vector<string>>& adj,
                   string start) {

    map<string, bool> visited;
    queue<string> q;
    vector<string> order;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        string node = q.front();
        q.pop();

        order.push_back(node);

        for (string neighbour : adj[node]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

    return order;
}

// Main Function
int main() {

    for (int i = 0; i < N; i++)
        INDEX[LANDMARKS[i]] = i;

    string start = "Park";

    vector<vector<int>> matrix = buildAdjacencyMatrix();
    map<string, vector<string>> adj = buildAdjacencyList();

    cout << "============================================================\n";
    cout << "                 CITY LANDMARKS GRAPH\n";
    cout << "============================================================\n";

    cout << "Landmarks: ";
    for (string name : LANDMARKS)
        cout << name << ", ";

    cout << "\nNumber of paths (edges): " << EDGES.size() << "\n\n";

    printAdjacencyMatrix(matrix);
    printAdjacencyList(adj);

    cout << "------------------------------------------------------------\n";
    cout << "DFS using ADJACENCY MATRIX, starting from '" << start << "'\n";
    cout << "------------------------------------------------------------\n";

    vector<bool> visited(N, false);
    vector<string> dfsOrder;

    dfs(INDEX[start], matrix, visited, dfsOrder);

    for (int i = 0; i < dfsOrder.size(); i++)
        cout << "Step " << i + 1 << ": visit " << dfsOrder[i] << endl;

    cout << "DFS visiting order: ";

    for (int i = 0; i < dfsOrder.size(); i++) {
        cout << dfsOrder[i];
        if (i != dfsOrder.size() - 1)
            cout << " -> ";
    }

    cout << "\n\n";

    cout << "------------------------------------------------------------\n";
    cout << "BFS using ADJACENCY LIST, starting from '" << start << "'\n";
    cout << "------------------------------------------------------------\n";

    vector<string> bfsOrder = bfs(adj, start);

    for (int i = 0; i < bfsOrder.size(); i++)
        cout << "Step " << i + 1 << ": visit " << bfsOrder[i] << endl;

    cout << "BFS visiting order: ";

    for (int i = 0; i < bfsOrder.size(); i++) {
        cout << bfsOrder[i];
        if (i != bfsOrder.size() - 1)
            cout << " -> ";
    }

    cout << endl;

    return 0;
}