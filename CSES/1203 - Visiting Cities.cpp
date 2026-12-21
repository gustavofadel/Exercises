#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

constexpr ll INF = 4000000000000000000LL;

vll dijkstra(int n, int src, const vector<vector<pair<int, int>>>& adj) {
    vll dist(n + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1), radj(n + 1);
    vector<tuple<int, int, int>> edges;
    edges.reserve(m);
    rep(i, 0, m) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].pb({b, c});
        radj[b].pb({a, c});
        edges.pb({a, b, c});
    }

    vll d1 = dijkstra(n, 1, adj);
    vll dn = dijkstra(n, n, radj);
    ll best = d1[n];

    vi nodes;
    rep(i, 1, n + 1) {
        if (d1[i] < INF && dn[i] < INF && d1[i] + dn[i] == best) {
            nodes.pb(i);
        }
    }

    sort(all(nodes), [&](int a, int b) {
        return d1[a] < d1[b];
    });

    int k = sz(nodes);
    vi pos(n + 1, -1);
    rep(i, 0, k) pos[nodes[i]] = i;

    vi maxReach(k, 0);
    for (auto [a, b, c] : edges) {
        if (pos[a] != -1 && pos[b] != -1 && d1[a] + c + dn[b] == best) {
            maxReach[pos[a]] = max(maxReach[pos[a]], pos[b]);
        }
    }

    vi ans;
    int mx = 0;
    rep(i, 0, k) {
        if (mx <= i) ans.pb(nodes[i]);
        mx = max(mx, maxReach[i]);
    }

    sort(all(ans));
    cout << sz(ans) << '\n';
    rep(i, 0, sz(ans)) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
