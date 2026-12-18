#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

vector<vi> adj;
vi tin, low;
vector<uint8_t> isArt;
int timer = 0;

void dfs(int u, int p) {
    tin[u] = low[u] = ++timer;
    int children = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (tin[v]) {
            low[u] = min(low[u], tin[v]);
        } else {
            ++children;
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (p != 0 && low[v] >= tin[u]) isArt[u] = 1;
        }
    }
    if (p == 0 && children >= 2) isArt[u] = 1;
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
    isArt.assign(n + 1, 0);
    dfs(1, 0);

    vi cities;
    rep(i, 1, n + 1) {
        if (isArt[i]) cities.pb(i);
    }

    cout << sz(cities) << '\n';
    rep(i, 0, sz(cities)) {
        if (i) cout << ' ';
        cout << cities[i];
    }
    cout << '\n';
    return 0;
}
