#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ld = long double;

int main() {
    fastio;
    int n, a, b;
    cin >> n >> a >> b;

    vector<ld> dp(6 * n + 1, 0.0L);
    dp[0] = 1.0L;

    rep(step, 0, n) {
        vector<ld> ndp(6 * n + 1, 0.0L);
        rep(s, step, 6 * step + 1) {
            if (dp[s] == 0.0L) continue;
            ld add = dp[s] / 6.0L;
            rep(face, 1, 7) ndp[s + face] += add;
        }
        dp.swap(ndp);
    }

    ld ans = 0.0L;
    rep(s, a, b + 1) ans += dp[s];

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}