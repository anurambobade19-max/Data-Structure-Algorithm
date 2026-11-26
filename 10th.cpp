#include <algorithm>
#include <array>
#include <climits>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>
using namespace std;

const int INF = INT_MAX / 4;

struct Edge {
    int to;
    int weight;
};

class CityGraph {
public:
    explicit CityGraph(int n) : n_(n), names_(n), adj_(n) {}

    void setName(int id, const string& name) {
        names_[id] = name;
    }

    const string& name(int id) const {
        return names_[id];
    }

    int size() const {
        return n_;
    }

    void addRoad(int u, int v, int minutes) {
        adj_[u].push_back({v, minutes});
        adj_[v].push_back({u, minutes});
    }

    void dijkstra(int src, vector<int>& dist, vector<int>& parent) const {
        dist.assign(n_, INF);
        parent.assign(n_, -1);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u])
                continue;

            for (const Edge& e : adj_[u]) {
                int nd = d + e.weight;

                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    parent[e.to] = u;
                    pq.push({nd, e.to});
                }
            }
        }
    }

private:
    int n_;
    vector<string> names_;
    vector<vector<Edge>> adj_;
};

vector<int> buildPath(const vector<int>& parent, int dst) {
    vector<int> path;

    for (int v = dst; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    return path;
}

int main() {
    const vector<string> names = {
        "Pizza Outlet", "Sunrise Colony", "Lake View", "Green Park",
        "Hill Top", "Old Town", "Market Road", "Riverside",
        "Tech Park"
    };

    CityGraph city(static_cast<int>(names.size()));

    for (int i = 0; i < city.size(); ++i)
        city.setName(i, names[i]);

    const vector<array<int, 3>> roads = {
        {0, 1, 4}, {0, 2, 7}, {0, 6, 5},
        {1, 2, 3}, {1, 3, 6},
        {2, 4, 8}, {2, 5, 9},
        {3, 4, 2}, {3, 5, 4}, {3, 6, 7},
        {4, 8, 9},
        {5, 6, 3}, {5, 7, 5},
        {6, 7, 6},
        {7, 8, 4}
    };

    for (const auto& r : roads)
        city.addRoad(r[0], r[1], r[2]);

    const int OUTLET = 0;

    const vector<int> customers = {1, 2, 3, 4, 5, 6, 7, 8};
    const int K = static_cast<int>(customers.size());

    vector<int> key;
    key.push_back(OUTLET);
    key.insert(key.end(), customers.begin(), customers.end());

    const int KEYS = K + 1;

    vector<vector<int>> D(KEYS, vector<int>(KEYS, INF));
    vector<vector<int>> P(KEYS);

    for (int a = 0; a < KEYS; ++a) {
        vector<int> dist;

        city.dijkstra(key[a], dist, P[a]);

        for (int b = 0; b < KEYS; ++b)
            D[a][b] = dist[key[b]];
    }

    for (int a = 0; a < KEYS; ++a) {
        for (int b = 0; b < KEYS; ++b) {
            if (D[a][b] >= INF) {
                cerr << "Some customers are unreachable from the outlet.\n";
                return 1;
            }
        }
    }

    const int FULL = (1 << K) - 1;

    vector<vector<int>> dp(1 << K, vector<int>(K, INF));
    vector<vector<int>> par(1 << K, vector<int>(K, -1));

    for (int i = 0; i < K; ++i)
        dp[1 << i][i] = D[0][i + 1];

    for (int mask = 1; mask <= FULL; ++mask) {
        for (int i = 0; i < K; ++i) {
            if (!(mask & (1 << i)) || dp[mask][i] >= INF)
                continue;

            for (int j = 0; j < K; ++j) {
                if (mask & (1 << j))
                    continue;

                int nmask = mask | (1 << j);
                int cand = dp[mask][i] + D[i + 1][j + 1];

                if (cand < dp[nmask][j]) {
                    dp[nmask][j] = cand;
                    par[nmask][j] = i;
                }
            }
        }
    }

    int bestEnd = 0;

    for (int i = 1; i < K; ++i) {
        if (dp[FULL][i] < dp[FULL][bestEnd])
            bestEnd = i;
    }

    vector<int> orderIdx;

    for (int mask = FULL, j = bestEnd; j != -1;) {
        orderIdx.push_back(j);

        int pj = par[mask][j];
        mask ^= (1 << j);
        j = pj;
    }

    reverse(orderIdx.begin(), orderIdx.end());

    cout << "==============================================================\n";
    cout << " PIZZA DELIVERY ROUTE PLANNER\n";
    cout << "==============================================================\n";
    cout << "Outlet: " << city.name(OUTLET) << "\n";
    cout << "Customers to serve: " << K << "\n\n";

    cout << "Shortest travel times (minutes) between key locations:\n";

    cout << setw(16) << " ";

    for (int b = 0; b < KEYS; ++b)
        cout << setw(6) << b;

    cout << "\n";

    for (int a = 0; a < KEYS; ++a) {
        cout << setw(2) << a << " "
             << left << setw(13) << city.name(key[a]) << right;

        for (int b = 0; b < KEYS; ++b)
            cout << setw(6) << D[a][b];

        cout << "\n";
    }

    cout << "\n";
    cout << "Optimal delivery route:\n";

    int previousKey = 0;
    int clock = 0;

    cout << " Start: " << city.name(OUTLET) << " (t = 0 min)\n";

    for (int stop = 0; stop < K; ++stop) {
        int k = orderIdx[stop] + 1;
        int leg = D[previousKey][k];

        clock += leg;

        cout << " Stop " << (stop + 1) << ": "
             << city.name(key[k])
             << " (leg " << leg
             << " min, arrive t = " << clock << " min)\n";

        vector<int> path = buildPath(P[previousKey], key[k]);

        cout << " via roads: ";

        for (size_t s = 0; s < path.size(); ++s) {
            cout << city.name(path[s]);

            if (s + 1 < path.size())
                cout << " -> ";
        }

        cout << "\n";

        previousKey = k;
    }

    cout << "\nTotal delivery time: "
         << dp[FULL][bestEnd] << " minutes\n";

    cout << "(The agent finishes at the last customer; no return trip is counted.)\n";

    return 0;
}