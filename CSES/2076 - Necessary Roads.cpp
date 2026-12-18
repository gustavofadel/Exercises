#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

vector<vi> adj;
vi tin, low;
vector<pair<int, int>> bridges;
int timer = 0;

void dfs(int u, int p) {
    tin[u] = low[u] = ++timer;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (tin[v]) {
            low[u] = min(low[u], tin[v]);
        } else {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) bridges.pb({u, v});
        }
    }
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vi());
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    dfs(1, 0);

    cout << sz(bridges) << '\n';
    for (auto [u, v] : bridges) {
        cout << u << ' ' << v << '\n';
    }
    return 0;
}
