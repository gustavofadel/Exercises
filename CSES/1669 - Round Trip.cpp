#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

vector<vi> adj;
vi parent;
vector<bool> vis;
int cycleStart = -1, cycleEnd = -1;

bool dfs(int u) {
    vis[u] = true;
    for (int v : adj[u]) {
        if (v == parent[u]) continue;
        if (vis[v]) {
            cycleStart = v;
            cycleEnd = u;
            return true;
        }
        parent[v] = u;
        if (dfs(v)) return true;
    }
    return false;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vi());
    parent.assign(n + 1, 0);
    vis.assign(n + 1, false);

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    rep(i, 1, n + 1) {
        if (!vis[i] && dfs(i)) break;
    }

    if (cycleStart == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vi cycle;
    cycle.pb(cycleStart);
    for (int cur = cycleEnd; cur != cycleStart; cur = parent[cur]) {
        cycle.pb(cur);
    }
    cycle.pb(cycleStart);

    cout << sz(cycle) << '\n';
    rep(i, 0, sz(cycle)) cout << cycle[i] << (i + 1 == sz(cycle) ? '\n' : ' ');
    return 0;
}