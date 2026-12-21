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

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vi cost(m + 1);
    rep(j, 1, m + 1) cin >> cost[j];

    vector<vector<pair<int, int>>> adj(n + m + 1);
    rep(j, 1, m + 1) {
        int k;
        cin >> k;
        int hub = n + j;
        adj[hub].reserve(k);
        rep(i, 0, k) {
            int city;
            cin >> city;
            adj[city].pb({hub, cost[j]});
            adj[hub].pb({city, 0});
        }
    }

    vll dist(n + m + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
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

    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        cout << dist[i];
    }
    cout << '\n';
    return 0;
}
