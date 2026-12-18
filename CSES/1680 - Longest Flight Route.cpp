#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1);
    vi indeg(n + 1, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        indeg[b]++;
    }

    queue<int> q;
    rep(i, 1, n + 1) {
        if (indeg[i] == 0) q.push(i);
    }

    vi dp(n + 1, 0), parent(n + 1, 0);
    dp[1] = 1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dp[u] > 0 && dp[u] + 1 > dp[v]) {
                dp[v] = dp[u] + 1;
                parent[v] = u;
            }
            if (--indeg[v] == 0) q.push(v);
        }
    }

    if (dp[n] == 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vi path;
    for (int cur = n; cur != 0; cur = parent[cur]) path.pb(cur);
    reverse(all(path));

    cout << sz(path) << '\n';
    rep(i, 0, sz(path)) cout << path[i] << (i + 1 == sz(path) ? '\n' : ' ');
    return 0;
}