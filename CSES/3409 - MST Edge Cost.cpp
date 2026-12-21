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

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (compSize[a] < compSize[b]) swap(a, b);
        par[b] = a;
        compSize[a] += compSize[b];
        return true;
    }
};

static const int LOG = 18;
static int up[LOG][100005];
static int mx[LOG][100005];

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Edge> origEdges(m);
    rep(i, 0, m) {
        cin >> origEdges[i].u >> origEdges[i].v >> origEdges[i].w;
        origEdges[i].id = i;
    }

    vector<Edge> sortedEdges = origEdges;
    sort(all(sortedEdges), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<char> inMst(m, 0);
    vector<vector<pair<int, int>>> tree(n + 1);
    ll mstCost = 0;

    for (const auto &e : sortedEdges) {
        if (dsu.unite(e.u, e.v)) {
            inMst[e.id] = 1;
            mstCost += e.w;
            tree[e.u].pb({e.v, e.w});
            tree[e.v].pb({e.u, e.w});
        }
    }

    vi depth(n + 1, -1);
    vi q;
    q.reserve(n);

    rep(root, 1, n + 1) {
        if (depth[root] != -1) continue;
        depth[root] = 0;
        up[0][root] = root;
        mx[0][root] = 0;
        q.clear();
        q.pb(root);
        int head = 0;
        while (head < sz(q)) {
            int u = q[head++];
            for (auto &e : tree[u]) {
                int v = e.first;
                int w = e.second;
                if (depth[v] == -1) {
                    depth[v] = depth[u] + 1;
                    up[0][v] = u;
                    mx[0][v] = w;
                    q.pb(v);
                }
            }
        }
    }

    rep(k, 1, LOG) {
        rep(v, 1, n + 1) {
            int mid = up[k - 1][v];
            up[k][v] = up[k - 1][mid];
            mx[k][v] = max(mx[k - 1][v], mx[k - 1][mid]);
        }
    }

    auto maxOnPath = [&](int u, int v) {
        int res = 0;
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        rep(k, 0, LOG) {
            if ((diff >> k) & 1) {
                res = max(res, mx[k][u]);
                u = up[k][u];
            }
        }
        if (u == v) return res;
        per(k, LOG - 1, 0) {
            if (up[k][u] != up[k][v]) {
                res = max(res, max(mx[k][u], mx[k][v]));
                u = up[k][u];
                v = up[k][v];
            }
        }
        res = max(res, max(mx[0][u], mx[0][v]));
        return res;
    };

    rep(i, 0, m) {
        if (inMst[i]) {
            cout << mstCost << '\n';
        } else {
            cout << mstCost - maxOnPath(origEdges[i].u, origEdges[i].v) + origEdges[i].w << '\n';
        }
    }
    return 0;
}
