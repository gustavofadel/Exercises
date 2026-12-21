#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

const int MOD = 1000000007;

int main() {
    fastio;
    int n;
    cin >> n;
    int bits = 1;
    while ((1 << bits) <= n) ++bits;
    int m = 1 << bits;
    vi cnt(m, 0);
    rep(i, 0, n) {
        int a;
        cin >> a;
        ++cnt[a];
    }
    rep(b, 0, bits) {
        int step = 1 << b;
        rep(mask, 0, m) {
            if (!(mask & step)) cnt[mask] += cnt[mask | step];
        }
    }
    vi pow2(n + 1, 1);
    rep(i, 1, n + 1) {
        pow2[i] = pow2[i - 1] * 2;
        if (pow2[i] >= MOD) pow2[i] -= MOD;
    }
    vi dp(m, 0);
    rep(mask, 0, m) {
        dp[mask] = pow2[cnt[mask]] - 1;
        if (dp[mask] < 0) dp[mask] += MOD;
    }
    rep(b, 0, bits) {
        int step = 1 << b;
        rep(mask, 0, m) {
            if (!(mask & step)) {
                dp[mask] -= dp[mask | step];
                if (dp[mask] < 0) dp[mask] += MOD;
            }
        }
    }
    rep(k, 0, n + 1) {
        if (k > 0) cout << ' ';
        cout << dp[k];
    }
    cout << '\n';
    return 0;
}
