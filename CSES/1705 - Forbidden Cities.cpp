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

constexpr int LOG = 19;

struct Frame {
    int u, pe, idx;
};

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<pair<int, int>>> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        if (a == b) continue;
        adj[a].pb({b, i});
        adj[b].pb({a, i});
    }

    vector<vi> bcAdj(2 * n + 2);
    vi tin(n + 1, 0), low(n + 1, 0), bccStk;
    vector<Frame> frames;
    int timer = 0, bcNodes = n;

    auto pushNode = [&](int u, int pe) {
        tin[u] = low[u] = ++timer;
        bccStk.pb(u);
        frames.pb({u, pe, 0});
    };

    pushNode(1, -1);
    while (!frames.empty()) {
        int u = frames.back().u;
        int pe = frames.back().pe;
        if (frames.back().idx < sz(adj[u])) {
            auto [v, eid] = adj[u][frames.back().idx++];
            if (eid == pe) continue;
            if (!tin[v]) {
                pushNode(v, eid);
            } else {
                low[u] = min(low[u], tin[v]);
            }
        } else {
            frames.pop_back();
            if (!frames.empty()) {
                int p = frames.back().u;
                low[p] = min(low[p], low[u]);
                if (low[u] >= tin[p]) {
                    int sq = ++bcNodes;
                    bcAdj[sq].pb(p);
                    bcAdj[p].pb(sq);
                    while (true) {
                        int x = bccStk.back();
                        bccStk.pop_back();
                        bcAdj[sq].pb(x);
                        bcAdj[x].pb(sq);
                        if (x == u) break;
                    }
                }
            }
        }
    }

    vector<vi> up(LOG, vi(bcNodes + 1, 1));
    vi depth(bcNodes + 1, 0), tinBC(bcNodes + 1, 0), toutBC(bcNodes + 1, 0);
    vi bcIdx(bcNodes + 1, 0), bcPar(bcNodes + 1, 0), dfsStk;
    int bcTimer = 0;

    dfsStk.pb(1);
    bcPar[1] = -1;
    up[0][1] = 1;
    depth[1] = 0;
    tinBC[1] = ++bcTimer;
    while (!dfsStk.empty()) {
        int u = dfsStk.back();
        if (bcIdx[u] < sz(bcAdj[u])) {
            int v = bcAdj[u][bcIdx[u]++];
            if (v != bcPar[u]) {
                bcPar[v] = u;
                up[0][v] = u;
                depth[v] = depth[u] + 1;
                tinBC[v] = ++bcTimer;
                dfsStk.pb(v);
            }
        } else {
            toutBC[u] = bcTimer;
            dfsStk.pop_back();
        }
    }

    rep(k, 1, LOG) {
        rep(i, 1, bcNodes + 1) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    auto isAnc = [&](int u, int v) -> bool {
        return tinBC[u] <= tinBC[v] && toutBC[v] <= toutBC[u];
    };

    auto getLca = [&](int a, int b) -> int {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        rep(k, 0, LOG) {
            if (diff & (1 << k)) a = up[k][a];
        }
        if (a == b) return a;
        per(k, LOG - 1, 0) {
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return up[0][a];
    };

    rep(qi, 0, q) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a == c || b == c) {
            cout << "NO\n";
            continue;
        }
        if (a == b) {
            cout << "YES\n";
            continue;
        }
        int l = getLca(a, b);
        if (isAnc(l, c) && (isAnc(c, a) || isAnc(c, b))) {
            cout << "NO\n";
        } else {
            cout << "YES\n";
        }
    }
    return 0;
}
