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

int main() {
    fastio;
    int n;
    cin >> n;

    vll dp(max(n + 1, 4), 0);
    dp[0] = 1;
    dp[1] = 1;
    dp[2] = 0;
    dp[3] = 0;

    rep(i, 4, n + 1) {
        ll v = ((ll)(i + 1) * dp[i - 1]
              - (ll)(i - 2) * dp[i - 2]
              - (ll)(i - 5) * dp[i - 3]
              + (ll)(i - 3) * dp[i - 4]) % MOD;
        if (v < 0) v += MOD;
        dp[i] = v;
    }

    cout << dp[n] << '\n';
    return 0;
}
