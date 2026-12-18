#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

constexpr int MOD = 1000000007;

int main() {
    fastio;
    int n;
    string pattern;
    cin >> n >> pattern;

    int m = sz(pattern);
    vi pi(m, 0);
    rep(i, 1, m) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) j = pi[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        pi[i] = j;
    }

    vector<array<int, 26>> aut(m);
    rep(i, 0, m) {
        rep(c, 0, 26) {
            if (i > 0 && pattern[i] != char('A' + c)) {
                aut[i][c] = aut[pi[i - 1]][c];
            } else {
                aut[i][c] = i + (pattern[i] == char('A' + c));
            }
        }
    }

    vi dp(m, 0), ndp(m, 0);
    dp[0] = 1;
    ll total = 1;

    rep(step, 0, n) {
        total = (total * 26) % MOD;
        fill(ndp.begin(), ndp.end(), 0);
        rep(j, 0, m) {
            if (!dp[j]) continue;
            rep(c, 0, 26) {
                int nj = aut[j][c];
                if (nj < m) {
                    ndp[nj] += dp[j];
                    if (ndp[nj] >= MOD) ndp[nj] -= MOD;
                }
            }
        }
        dp.swap(ndp);
    }

    ll bad = 0;
    rep(j, 0, m) {
        bad += dp[j];
        if (bad >= MOD) bad -= MOD;
    }

    cout << (total - bad + MOD) % MOD << '\n';
    return 0;
}
