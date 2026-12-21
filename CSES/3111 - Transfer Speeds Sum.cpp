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

    ll uniteAndCount(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return 0;
        ll pairs = (ll)compSize[a] * compSize[b];
        if (compSize[a] < compSize[b]) swap(a, b);
        par[b] = a;
        compSize[a] += compSize[b];
        return pairs;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Edge> edges(n - 1);
    rep(i, 0, n - 1) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(all(edges), [](const Edge &a, const Edge &b) {
        return a.w > b.w;
    });

    DSU dsu(n);
    ll ans = 0;
    for (const auto &e : edges) {
        ans += (ll)e.w * dsu.uniteAndCount(e.u, e.v);
    }

    cout << ans << '\n';
    return 0;
}
