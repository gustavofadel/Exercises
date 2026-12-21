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

static constexpr ll MOD = 1000000007;

static vll solveColor(vi &lens) {
    sort(all(lens));
    int m = sz(lens);
    vll dp(m + 1, 0);
    dp[0] = 1;
    rep(i, 0, m) {
        int L = lens[i];
        per(j, i + 1, 1) {
            int avail = L - (j - 1);
            if (avail > 0) {
                dp[j] = (dp[j] + dp[j - 1] * avail) % MOD;
            }
        }
    }
    return dp;
}

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    if (k > 2 * n - 1) {
        cout << 0 << '\n';
        return 0;
    }

    vi evenLens, oddLens;
    rep(d, 0, 2 * n - 1) {
        int len = d < n ? d + 1 : 2 * n - 1 - d;
        if (d % 2 == 0) {
            evenLens.pb(len);
        } else {
            oddLens.pb(len);
        }
    }

    vll evenDp = solveColor(evenLens);
    vll oddDp = solveColor(oddLens);

    ll ans = 0;
    int lo = max(0, k - (sz(oddDp) - 1));
    int hi = min(k, sz(evenDp) - 1);
    rep(j, lo, hi + 1) {
        ans = (ans + evenDp[j] * oddDp[k - j]) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
