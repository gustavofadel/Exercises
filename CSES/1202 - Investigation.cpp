#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pil = pair<int, ll>;
using pli = pair<ll, int>;

const ll INF = 4e18;
const int MOD = 1e9 + 7;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vector<pil>> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        adj[a].pb({b, c});
    }

    vll dist(n + 1, INF);
    vi ways(n + 1, 0), minF(n + 1, 0), maxF(n + 1, 0);
    priority_queue<pli, vector<pli>, greater<pli>> pq;

    dist[1] = 0;
    ways[1] = 1;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;

        for (auto &[v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                ways[v] = ways[u];
                minF[v] = minF[u] + 1;
                maxF[v] = maxF[u] + 1;
                pq.push({dist[v], v});
            } else if (d + w == dist[v]) {
                ways[v] += ways[u];
                if (ways[v] >= MOD) ways[v] -= MOD;
                minF[v] = min(minF[v], minF[u] + 1);
                maxF[v] = max(maxF[v], maxF[u] + 1);
            }
        }
    }

    cout << dist[n] << ' ' << ways[n] << ' ' << minF[n] << ' ' << maxF[n] << '\n';
    return 0;
}