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

constexpr int LOG = 18;
constexpr int INF = 1e9;

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi coin(n + 1);
    rep(i, 1, n + 1) cin >> coin[i];

    vector<vi> adj(n + 1);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    vi dCoin(n + 1, INF);
    queue<int> bfs;
    rep(i, 1, n + 1) {
        if (coin[i]) {
            dCoin[i] = 0;
            bfs.push(i);
        }
    }
    while (!bfs.empty()) {
        int u = bfs.front();
        bfs.pop();
        for (int v : adj[u]) {
            if (dCoin[v] > dCoin[u] + 1) {
                dCoin[v] = dCoin[u] + 1;
                bfs.push(v);
            }
        }
    }

    vector<vi> up(LOG, vi(n + 1, 1));
    vector<vi> mn(LOG, vi(n + 1, INF));
    vi depth(n + 1, -1);

    vi order;
    order.reserve(n);
    depth[1] = 0;
    up[0][1] = 1;
    order.pb(1);
    rep(idx, 0, sz(order)) {
        int u = order[idx];
        for (int v : adj[u]) {
            if (depth[v] == -1) {
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                order.pb(v);
            }
        }
    }

    rep(i, 1, n + 1) mn[0][i] = dCoin[i];
    rep(k, 1, LOG) {
        rep(i, 1, n + 1) {
            int mid = up[k - 1][i];
            up[k][i] = up[k - 1][mid];
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][mid]);
        }
    }

    rep(qi, 0, q) {
        int a, b;
        cin >> a >> b;
        int origA = a, origB = b;
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        int best = INF;
        rep(k, 0, LOG) {
            if (diff & (1 << k)) {
                best = min(best, mn[k][a]);
                a = up[k][a];
            }
        }
        int lca;
        if (a == b) {
            best = min(best, dCoin[a]);
            lca = a;
        } else {
            per(k, LOG - 1, 0) {
                if (up[k][a] != up[k][b]) {
                    best = min(best, min(mn[k][a], mn[k][b]));
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            best = min(best, min(dCoin[a], dCoin[b]));
            lca = up[0][a];
            best = min(best, dCoin[lca]);
        }
        int dist = depth[origA] + depth[origB] - 2 * depth[lca];
        cout << dist + 2 * best << '\n';
    }
    return 0;
}
