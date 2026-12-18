#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const ll INF = 4e18;

struct Edge {
    int u, v;
    ll w;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    vector<vi> revAdj(n + 1);
    rep(i, 0, m) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        revAdj[edges[i].v].pb(edges[i].u);
    }

    vector<bool> canReachN(n + 1, false);
    queue<int> q;
    canReachN[n] = true;
    q.push(n);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : revAdj[u]) {
            if (!canReachN[v]) {
                canReachN[v] = true;
                q.push(v);
            }
        }
    }

    vll dist(n + 1, -INF);
    dist[1] = 0;

    rep(iter, 0, n - 1) {
        for (const auto &e : edges) {
            if (dist[e.u] != -INF && dist[e.u] + e.w > dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }

    for (const auto &e : edges) {
        if (dist[e.u] != -INF && dist[e.u] + e.w > dist[e.v]) {
            if (canReachN[e.v]) {
                cout << -1 << '\n';
                return 0;
            }
        }
    }

    cout << dist[n] << '\n';
    return 0;
}