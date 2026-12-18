#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

vector<bool> bfs(int n, const vector<vi> &g) {
    vector<bool> vis(n + 1, false);
    queue<int> q;
    vis[1] = true;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
            if (!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
    }
    return vis;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1), revAdj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        revAdj[b].pb(a);
    }

    vector<bool> vis1 = bfs(n, adj);
    rep(i, 1, n + 1) {
        if (!vis1[i]) {
            cout << "NO\n1 " << i << '\n';
            return 0;
        }
    }

    vector<bool> vis2 = bfs(n, revAdj);
    rep(i, 1, n + 1) {
        if (!vis2[i]) {
            cout << "NO\n" << i << " 1\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}