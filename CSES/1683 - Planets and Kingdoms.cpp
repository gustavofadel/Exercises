#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
using vi = vector<int>;

vector<vi> adj, revAdj;
vi order, comp;
vector<bool> vis;

void dfs1(int u) {
    vis[u] = true;
    for (int v : adj[u]) {
        if (!vis[v]) dfs1(v);
    }
    order.pb(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : revAdj[u]) {
        if (comp[v] == -1) dfs2(v, c);
    }
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vi());
    revAdj.assign(n + 1, vi());
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        revAdj[b].pb(a);
    }

    vis.assign(n + 1, false);
    rep(i, 1, n + 1) {
        if (!vis[i]) dfs1(i);
    }

    reverse(all(order));
    comp.assign(n + 1, -1);
    int sccCount = 0;
    for (int u : order) {
        if (comp[u] == -1) dfs2(u, ++sccCount);
    }

    cout << sccCount << '\n';
    rep(i, 1, n + 1) cout << comp[i] << (i == n ? '\n' : ' ');
    return 0;
}