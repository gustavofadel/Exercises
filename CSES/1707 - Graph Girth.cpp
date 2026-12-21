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

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    const int INF = 1e9;
    int ans = INF;
    vector<vi> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        if (a == b) {
            ans = 1;
        } else {
            adj[a].pb(b);
            adj[b].pb(a);
        }
    }

    vi dist(n + 1), par(n + 1), q(n + 1);
    rep(s, 1, n + 1) {
        fill(all(dist), -1);
        int head = 0, tail = 0;
        dist[s] = 0;
        par[s] = -1;
        q[tail++] = s;

        while (head < tail) {
            int u = q[head++];
            if (2 * dist[u] + 1 >= ans) break;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                    q[tail++] = v;
                } else if (v != par[u]) {
                    ans = min(ans, dist[u] + dist[v] + 1);
                }
            }
        }
    }

    cout << (ans == INF ? -1 : ans) << '\n';
    return 0;
}
