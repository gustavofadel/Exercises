#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;
using pii = pair<int, int>;

pii bfs(int start, int n, const vector<vi> &adj) {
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

    return {farthest, dist[farthest]};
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

    auto [u, d1] = bfs(1, n, adj);
    auto [v, diameter] = bfs(u, n, adj);

    cout << diameter << '\n';
    return 0;
}