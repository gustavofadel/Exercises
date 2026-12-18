#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

const ll INF = 4e18;

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    vector<vll> dist(n + 1, vll(n + 1, INF));
    rep(i, 1, n + 1) dist[i][i] = 0;

    rep(i, 0, m) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b], c);
        dist[b][a] = min(dist[b][a], c);
    }

    rep(k, 1, n + 1) {
        rep(i, 1, n + 1) {
            if (dist[i][k] == INF) continue;
            rep(j, 1, n + 1) {
                if (dist[k][j] == INF) continue;
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << (dist[a][b] == INF ? -1 : dist[a][b]) << '\n';
    }

    return 0;
}