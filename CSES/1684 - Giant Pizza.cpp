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

void addClause(int u, int v) {
    adj[u ^ 1].pb(v);
    adj[v ^ 1].pb(u);
    revAdj[v].pb(u ^ 1);
    revAdj[u].pb(v ^ 1);
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    int totalNodes = 2 * m;
    adj.assign(totalNodes, vi());
    revAdj.assign(totalNodes, vi());

    rep(i, 0, n) {
        char s1, s2;
        int x1, x2;
        cin >> s1 >> x1 >> s2 >> x2;
        int u = 2 * (x1 - 1) + (s1 == '-' ? 1 : 0);
        int v = 2 * (x2 - 1) + (s2 == '-' ? 1 : 0);
        addClause(u, v);
    }

    vis.assign(totalNodes, false);
    rep(i, 0, totalNodes) {
        if (!vis[i]) dfs1(i);
    }

    reverse(all(order));
    comp.assign(totalNodes, -1);
    int sccCount = 0;
    for (int u : order) {
        if (comp[u] == -1) dfs2(u, sccCount++);
    }

    vector<char> ans(m);
    rep(i, 0, m) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        ans[i] = (comp[2 * i] > comp[2 * i + 1] ? '+' : '-');
    }

    rep(i, 0, m) cout << ans[i] << (i + 1 == m ? '\n' : ' ');
    return 0;
}