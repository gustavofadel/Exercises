#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

pair<int, vi> bfs(int start, int n, const vector<vi> &adj) {
    vi dist(n + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    int farthest = start;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        farthest = u;
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return {farthest, dist};
}

int main() {
    fastio;
    int n;
    cin >> n;

    vector<vi> adj(n + 1);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    auto [u, _] = bfs(1, n, adj);
    auto [v, distU] = bfs(u, n, adj);
    auto [__, distV] = bfs(v, n, adj);

    rep(i, 1, n + 1) {
        cout << max(distU[i], distV[i]) << (i == n ? '\n' : ' ');
    }

    return 0;
}