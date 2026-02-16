#include "bits/stdc++.h"
using namespace std;
#define all(x) begin(x),end(x)
typedef long long ll;
typedef unsigned long long ull;
typedef vector<ull> vi;

const ull oo = 1e12;
// Offline Dynamic MST implementation credited to tutorial at https://codeforces.com/blog/entry/105192

struct DSU{
    vector<ull> sz,parent;
    ull components;
    void reset(ull n) {
        fill(sz.begin(),sz.begin()+n,1);
        iota(parent.begin(),parent.begin()+n,0);
        components=n;
    }
    DSU(ull n) : sz(n),parent(n) {
        reset(n);
    }
    void link(ull a, ull b) {
        components--;
        if(sz[a]<sz[b]) swap(a,b);
        sz[a]+=sz[b];
        parent[b] = a;
    }
    bool unite(ull a, ull b) {
        ull pa = find(a), pb = find(b);
        if(pa!=pb) {
            link(pa,pb);
            return true;
        }
        return false;
    }
    ull find(ull a) {
        return parent[a] == a ? a : (parent[a] = find(parent[a]));
    }
};

class DisjointSet {
    vector<int> parent, rank;
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int a) {
        return parent[a] == a ? a : (parent[a] = find(parent[a]));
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

struct dynamicMST {
    struct edge {
        ull l,r;
        ull u,v,w;
        bool operator<(const edge& o) {
            return w<o.w;
        }
    };
    vector<edge> ives; // edges + time interval that they are active.
    vector<array<ull,3>> startes; 
    vi touch; // last time this edge was touched
    ull totaln;
    DSU dsu,dsu2;
    vi id;
    dynamicMST(vector<array<ull,3>> ES, ull n) : startes(ES), touch(ES.size()), totaln(n), dsu(n),dsu2(n), id(n)  {
        // give all edges upfront.
    }
    ull q=0;
    void update(ull i, ull x) {
        // update edge weight of edge i to x
        // if you want to delete the edge, just set it to infinity
        q++;
        auto& [u,v,w] = startes[i];
        ives.push_back({touch[i],q,u,v,w});
        touch[i]=q;
        w = x;
    }
    vector<ll> ans;
    void solve(ull l, ull r, vector<edge> es, ull n, ll cost=0) {
        // remove edges that don't belong to this interval
        es.erase(stable_partition(all(es),[&](const edge& e) {return !(e.r<=l or r<=e.l);}),es.end());
        dsu.reset(n),dsu2.reset(n);

        // compressing connected components
        for(auto& e : es) if(l<e.l or e.r<r) { // active edges
            dsu.unite(e.u,e.v);
        }
        
        for(auto& e : es) if(e.l<=l and r<=e.r) { // fully overlapping edges
            if(dsu.unite(e.u,e.v)) {
                cost+=e.w;
                dsu2.unite(e.u,e.v);
            }
        }

        if(l+1==r) { // base case, we found the MST.
            ans[l]=cost;
            return;
        }

        ull cnt=0; // relabel all connected components to 0...cnt-1
        for(ull i=0;i<n;++i) if(dsu2.find(i)==i) id[i]=cnt++;
        dsu.reset(cnt);
        for(auto& e : es) { // relabeling and marking useless edges
            e.u = id[dsu2.find(e.u)], e.v = id[dsu2.find(e.v)];
            if(e.l<=l and r<=e.r) {
                if(!dsu.unite(e.u,e.v)) e.l=oo,e.r=-oo; // mark useless edge, will get deleted in next step
            }
        }
        ull m = (l+r)/2;
        solve(l,m,es,cnt,cost);
        solve(m,r,es,cnt,cost);
    }
    vector<ll> run() {
        ull m = startes.size();
        q++; 
        for(ull i=0;i<m;++i) {
            auto& [u,v,w] = startes[i];
            ives.push_back({touch[i],q,u,v,w});
        }
        
        sort(all(ives)); // (q+m) log(q+m) time
        ans.resize(q);
        solve(0,q,ives,totaln); // (q+m) log(q) alpha(n) time
        return ans;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ull testcases=1;
    for (ull p = 0; p < testcases; p++){
        ull n,m,q; cin >> n >> m;
        ull k; cin>>k;
        vector<array<ull,3>> es;
        vector<array<ull,4>> initial_edges(m);
        int i = 0;
        vector<pair<ull, ull>> red_edges;
        for (auto& [u,v,w,r] : initial_edges){
            cin >> u >> v >> w >> r;
        }
        DSU dsu(n);
        DSU dsu2(n);
        sort(initial_edges.begin(), initial_edges.end(), [&](auto& a, auto& b){
            return a[2] < b[2] || (a[2] == b[2] && a[3] < b[3]);
        });
        for (auto& [u,v,w,r] : initial_edges){
            if (r==0){
                dsu.unite(u, v);
                if (dsu2.unite(u, v)){
                    es.push_back({u, v, w});
                    i++;
                }
            }
            else if (dsu.unite(u, v)){
                es.push_back({u, v, w});     
                red_edges.push_back({w, i});
                i++;
            }
        }
        dynamicMST mst(es,n);
        q=red_edges.size();
        for(ull i=q;i>0;--i) {
            ull k=red_edges[i-1].second,d=oo;
            mst.update(k,d);
        }
        auto ans = mst.run();
        vector<ull> costs;
        for(int i=1;i<=q;++i) { // ans[0] gives the MST cost of the initial MST.
            costs.push_back(ans[i]-ans[i-1]);
        }
        sort(costs.begin(), costs.end());
        int sum = ans[0];
        if (sum>k){
            cout << -1 << "\n";
            continue;
        }
        ull answer=-1;
        for (int i=0; i<q; i++){
            sum+=costs[i];
            if (sum>k){
                answer=i;
                sum-=costs[i];
				break;
            }
        }
        if (answer==-1){
            cout << 0 << "\n";
			cout << sum << "\n";
        }
        else {
            cout << q-answer << "\n";
			cout << sum << "\n";
		}
	}    
}