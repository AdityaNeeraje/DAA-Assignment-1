#include<bits/stdc++.h>
using namespace std;

#define ull unsigned long long

class Edge{
public:
    ull source;
    ull destination;
    ull weight;
    bool in_mst;
    bool red; 

    Edge(ull u, ull v, ull w, bool red){
        this->source=u;
        this->destination=v;
        this->weight=w;
        this->in_mst=false;
        this->red=red;
    }
};

struct EdgeComparator {
    bool operator()(const Edge &a, const Edge &b) const {
        if (a.weight != b.weight) 
            return a.weight < b.weight; // Sort by weight (ascending)
        return a.red < b.red; // If weights are the same, prioritize red edges
    }
};

class Graph{
public:
    ull n;
    // vector<vector<pair<ull, ull>>> adj;
    // Graph(ull n){
    //     this->n = n;
    //     adj.resize(n);
    // }
    // vector<vector<Edge>> minimum_spanning_tree;
    // map<Edge*, Edge*> pointer_to_change;

    // void addEdge(ull u, ull v, ull w){
    //     adj[u].push_back({v, w});
    //     adj[v].push_back({u, w});
    // }

    void kruskals(){

    }
};

class DSU{
    int n;
    vector<int> parent, rank;
public:
    DSU(int n){
        this->n = n;
        parent.resize(n);
        rank.resize(n);
        for(int i=0; i<n; i++){
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int find(int u){
        if(parent[u] == u) return u;
        parent[u] = find(parent[u]);
        return parent[u];
    }

    void merge(int u, int v){
        u = find(u);
        v = find(v);
        if(u != v){
            if(rank[u] < rank[v]) swap(u, v);
            parent[v] = u;
            if(rank[u] == rank[v]) rank[u]++;
        }
    }
};

int main(){
    ull testcases; cin>>testcases;
    for (unsigned int p = 0; p < testcases; p++){
        ull n, m;
        cin >> n >> m;
        DSU dsu(n);
        vector<Edge> all_edges;
        for (ull i = 0; i < m; i++){
            ull u, v, w, red; cin>>u>>v>>w>>red;
            all_edges.push_back(Edge(u-1, v-1, w, red));
        }
        sort(all_edges.begin(), all_edges.end(), EdgeComparator());
        vector<vector<ull>> adj;
        for (auto edge: all_edges){
            cout << edge.source << " " << edge.destination << "\n";
        }
    }

}