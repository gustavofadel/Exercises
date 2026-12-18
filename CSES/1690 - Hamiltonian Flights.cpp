#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

const int MOD = 1e9 + 7;

int dp[1 << 20][20];

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a - 1].pb(b - 1);
    }

    int fullMask = (1 << n) - 1;
    dp[1][0] = 1;

    for (int mask = 1; mask < fullMask; mask += 2) {
        if (mask & (1 << (n - 1))) continue;
        rep(u, 0, n - 1) {
            int ways = dp[mask][u];
            if (!ways) continue;
            for (int v : adj[u]) {
                if (!(mask & (1 << v))) {
                    int nmask = mask | (1 << v);
                    dp[nmask][v] += ways;
                    if (dp[nmask][v] >= MOD) dp[nmask][v] -= MOD;
                }
            }
        }
    }

    cout << dp[fullMask][n - 1] << '\n';
    return 0;
}