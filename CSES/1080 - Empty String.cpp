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
    string s;
    cin >> s;
    int n = sz(s);
    if (n & 1) {
        cout << 0 << '\n';
        return 0;
    }

    int half = n / 2;
    vector<vi> comb(half + 1, vi(half + 1, 0));
    rep(i, 0, half + 1) {
        comb[i][0] = 1;
        rep(j, 1, i + 1) {
            int v = comb[i - 1][j - 1] + comb[i - 1][j];
            if (v >= MOD) v -= MOD;
            comb[i][j] = v;
        }
    }

    vector<vi> dp(n + 2, vi(n + 2, 0));
    rep(i, 1, n + 2) {
        dp[i][i - 1] = 1;
    }

    for (int len = 2; len <= n; len += 2) {
        int totalPairs = len / 2;
        rep(l, 1, n - len + 2) {
            int r = l + len - 1;
            ll sum = 0;
            for (int k = l + 1; k <= r; k += 2) {
                if (s[l - 1] == s[k - 1]) {
                    ll ways = (ll)dp[l + 1][k - 1] * dp[k + 1][r] % MOD;
                    sum = (sum + ways * comb[totalPairs][(k - l + 1) / 2]) % MOD;
                }
            }
            dp[l][r] = (int)sum;
        }
    }

    cout << dp[1][n] << '\n';
    return 0;
}
