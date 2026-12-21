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

struct DSU {
    vi p, r;
    DSU(int n) : p(n + 1), r(n + 1, 0) {
        iota(all(p), 0);
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) ++r[a];
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    DSU dsu(n);
    vector<vi> adj(n + 1);
    vi indeg(n + 1, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        if (a == b) continue;
        dsu.unite(a, b);
        adj[a].pb(b);
        ++indeg[b];
    }

    queue<int> q;
    vi done(n + 1, 0);
    rep(i, 1, n + 1) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        done[u] = 1;
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    vi hasCycle(n + 1, 0);
    rep(i, 1, n + 1) {
        if (!done[i]) hasCycle[dsu.find(i)] = 1;
    }

    int acyclicComps = 0;
    rep(i, 1, n + 1) {
        if (dsu.find(i) == i && !hasCycle[i]) ++acyclicComps;
    }

    cout << n - acyclicComps << '\n';
    return 0;
}
