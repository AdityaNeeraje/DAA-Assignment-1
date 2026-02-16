#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

// Disjoint Set Union (DSU) with path compression and union by rank
class DisjointSet {
    vector<int> parent, rank;
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // Path compression
        return parent[x];
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return false;
        
        if (rank[rootX] > rank[rootY])
            parent[rootY] = rootX;
        else if (rank[rootX] < rank[rootY])
            parent[rootX] = rootY;
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        return true;
    }
};

// Function to compute MST using Kruskal's Algorithm
pair<int, vector<pair<int, int>>> kruskalMST(int n, vector<pair<int, pair<int, pair<int, int>>>>& edges, set<pair<int, int>>& excludedIndices) {
    // Remove excluded edges BEFORE sorting
    vector<pair<int, pair<int, int>>> filteredEdges;
    for (auto &e : excludedIndices)
        cout << e.first << " "  << e.second << "\n";

    for (const auto& e : edges) {
        if (excludedIndices.count({e.second.first, e.second.second.first})) // Skip excluded edges
        filteredEdges.push_back({e.second.second.second, {e.second.first, e.second.second.first}}); // {weight, {u, v}}
    }

    // Sort filtered edges by weight
    sort(filteredEdges.begin(), filteredEdges.end());
    cout << "Filtered Edges: \n";
    for (auto &e : filteredEdges)
        cout << e.first << " " << e.second.first << " " << e.second.second << "\n";

    DisjointSet dsu(n);
    int mstWeight = 0;
    vector<pair<int, int>> mstEdges;

    for (const auto& e : filteredEdges) {
        int weight = e.first;
        int u = e.second.first;
        int v = e.second.second;
        
        if (dsu.unite(u, v)) {
            mstWeight += weight;
            mstEdges.push_back({u, v});
            if (mstEdges.size() == n - 1) break; // MST complete
        }
    }

    if (mstEdges.size() != n - 1) 
        return {-1, {}}; // No MST possible

    return {mstWeight, mstEdges};
}

int main() {
    int n, m;
    cin >> n >> m;  // Number of nodes and edges
    int k; cin>>k;

    vector<pair<int, pair<int, pair<int, int>>>> edges; // (index, (u, (v, weight)))
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;  // Read edge (u, v, weight)
        int b;
        cin >> b;
        edges.push_back({i, {u, {v, w}}});  // Store with original index
    }

    // int k;
    cin >> k;  // Number of excluded edges
    k=m-k;
    set<pair<int, int>> included_edges;
    for (int i = 0; i < k; i++) {
        int u, v, x, y;
        cin >> u >> v >> x >> y;  // Read excluded edge (u, v)
        included_edges.insert({u, v});
        // int idx;
        // cin >> idx;
        // excludedIndices.insert(idx);
    }
    // excludedIndices.clear();

    auto result = kruskalMST(n, edges, included_edges);

    if (result.first == -1)
        cout << "No MST possible\n";
    else {
        cout << "MST Weight: " << result.first << "\n";
        cout << "Edges in MST:\n";
        for (auto &e : result.second)
            cout << e.first << " " << e.second << "\n";
    }

    return 0;
}
