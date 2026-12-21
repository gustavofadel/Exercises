#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Edge {
    int u;
    int v;
    int w;
    int id;
};

struct DSU {
    vi par, compSize;

    DSU(int n) : par(n + 1), compSize(n + 1, 1) {
        iota(all(par), 0);
    }

    int find(int x) {
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (compSize[a] < compSize[b]) swap(a, b);
        par[b] = a;
        compSize[a] += compSize[b];
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    rep(i, 0, m) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
    }

    sort(all(edges), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<char> ans(m, 0);

    for (int l = 0; l < m; ) {
        int r = l;
        while (r < m && edges[r].w == edges[l].w) ++r;
        rep(i, l, r) {
            if (dsu.find(edges[i].u) != dsu.find(edges[i].v)) {
                ans[edges[i].id] = 1;
            }
        }
        rep(i, l, r) {
            dsu.unite(edges[i].u, edges[i].v);
        }
        l = r;
    }

    rep(i, 0, m) {
        cout << (ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
