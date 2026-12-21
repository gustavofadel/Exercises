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

    vll dp(n + 1, 0);
    dp[1] = 1;

    rep(i, 2, n + 1) {
        per(j, i, 1) {
            dp[j] = (dp[j] * j + dp[j - 1] * (i - j + 1)) % MOD;
        }
    }

    rep(k, 1, n + 1) {
        cout << dp[k] << '\n';
    }
    return 0;
}
