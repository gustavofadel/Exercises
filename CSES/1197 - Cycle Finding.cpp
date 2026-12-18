#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Edge {
    int u, v;
    ll w;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    rep(i, 0, m) cin >> edges[i].u >> edges[i].v >> edges[i].w;

    vll dist(n + 1, 0);
    vi parent(n + 1, -1);
    int x = -1;

    rep(iter, 0, n) {
        x = -1;
        for (const auto &e : edges) {
            if (dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                parent[e.v] = e.u;
                x = e.v;
            }
        }
    }

    if (x == -1) {
        cout << "NO\n";
        return 0;
    }

    rep(i, 0, n) x = parent[x];

    vi cycle;
    for (int cur = x;; cur = parent[cur]) {
        cycle.pb(cur);
        if (cur == x && sz(cycle) > 1) break;
    }
    reverse(all(cycle));

    cout << "YES\n";
    rep(i, 0, sz(cycle)) cout << cycle[i] << (i + 1 == sz(cycle) ? '\n' : ' ');
    return 0;
}