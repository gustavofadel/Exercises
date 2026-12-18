#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vi = vector<int>;

const ll MOD = 1e9 + 7;

int main() {
    fastio;
    int n;
    cin >> n;

    vi p(n + 1);
    rep(i, 1, n + 1) cin >> p[i];

    vi spf(n + 1);
    iota(spf.begin(), spf.end(), 0);
    for (int i = 2; 1LL * i * i <= n; ++i) {
        if (spf[i] == i) {
            for (int j = i * i; j <= n; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }

    vector<bool> vis(n + 1, false);
    vi maxExp(n + 1, 0);

    rep(i, 1, n + 1) {
        if (vis[i]) continue;
        int len = 0, cur = i;
        while (!vis[cur]) {
            vis[cur] = true;
            cur = p[cur];
            len++;
        }
        while (len > 1) {
            int prime = spf[len], exp = 0;
            while (len % prime == 0) {
                len /= prime;
                exp++;
            }
            maxExp[prime] = max(maxExp[prime], exp);
        }
    }

    ll ans = 1;
    rep(i, 2, n + 1) {
        rep(e, 0, maxExp[i]) ans = ans * i % MOD;
    }

    cout << ans << '\n';
    return 0;
}