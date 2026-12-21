#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;
    int bits = 0;
    while ((1 << bits) < n) ++bits;
    int m = 1 << bits;
    vi dp(m, 0);
    rep(i, 0, n) cin >> dp[i];
    rep(b, 0, bits) {
        int step = 1 << b;
        rep(mask, 0, m) {
            if (mask & step) dp[mask] ^= dp[mask ^ step];
        }
    }
    rep(i, 0, n) {
        if (i > 0) cout << ' ';
        cout << dp[i];
    }
    cout << '\n';
    return 0;
}
