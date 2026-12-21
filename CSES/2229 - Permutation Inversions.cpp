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

static constexpr int MOD = 1000000007;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    int maxInv = n * (n - 1) / 2;
    k = min(k, maxInv - k);

    vi dp(k + 1, 0), ndp(k + 1, 0);
    dp[0] = 1;

    rep(i, 1, n + 1) {
        int lim = min(k, i * (i - 1) / 2);
        int cur = 0;
        rep(j, 0, lim + 1) {
            cur += dp[j];
            if (cur >= MOD) cur -= MOD;
            if (j >= i) {
                cur -= dp[j - i];
                if (cur < 0) cur += MOD;
            }
            ndp[j] = cur;
        }
        dp.swap(ndp);
    }

    cout << dp[k] << '\n';
    return 0;
}
