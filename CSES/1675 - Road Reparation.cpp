#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using vi = vector<int>;

struct Edge {
    int u, v, w;
};

struct DSU {
    vi parent, sz;
    DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    rep(i, 0, m) cin >> edges[i].u >> edges[i].v >> edges[i].w;

    sort(all(edges), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    ll totalCost = 0;
    int usedEdges = 0;

    for (const auto &e : edges) {
        if (dsu.unite(e.u, e.v)) {
            totalCost += e.w;
            usedEdges++;
        }
    }

    if (usedEdges == n - 1) cout << totalCost << '\n';
    else cout << "IMPOSSIBLE\n";

    return 0;
}