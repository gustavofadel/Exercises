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

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi coin(n + 1);
    int root = 1;
    rep(i, 1, n + 1) {
        cin >> coin[i];
        if (coin[i]) root = i;
    }

    vector<vi> adj(n + 1);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    vector<vi> up(LOG, vi(n + 1, root));
    vi depth(n + 1, -1);
    vi order;
    order.reserve(n);
    depth[root] = 0;
    up[0][root] = root;
    order.pb(root);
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

    vi inSteiner(n + 1, 0);
    int steinerNodes = 0;
    per(idx, n - 1, 0) {
        int u = order[idx];
        if (coin[u]) inSteiner[u] = 1;
        if (inSteiner[u]) {
            ++steinerNodes;
            if (u != root) inSteiner[up[0][u]] = 1;
        }
    }
    int steinerEdges = steinerNodes - 1;

    vi outDist(n + 1, 0);
    rep(idx, 1, n) {
        int u = order[idx];
        if (inSteiner[u]) outDist[u] = 0;
        else outDist[u] = outDist[up[0][u]] + 1;
    }

    rep(k, 1, LOG) {
        rep(i, 1, n + 1) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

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
        int a, b;
        cin >> a >> b;
        int l = getLca(a, b);
        ll totalEdges = (ll)steinerEdges + outDist[a] + outDist[b] - outDist[l];
        ll distAB = (ll)depth[a] + depth[b] - 2LL * depth[l];
        cout << 2LL * totalEdges - distAB << '\n';
    }
    return 0;
}
