#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

const int MOD = 1e9 + 7;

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

    vi dp(n + 1, 0);
    dp[1] = 1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            dp[v] += dp[u];
            if (dp[v] >= MOD) dp[v] -= MOD;
            if (--indeg[v] == 0) q.push(v);
        }
    }

    cout << dp[n] << '\n';
    return 0;
}