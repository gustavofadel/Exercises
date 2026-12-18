#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vi a(n), b(m);
    rep(i, 0, n) cin >> a[i];
    rep(j, 0, m) cin >> b[j];

    vector<vi> dp(n + 1, vi(m + 1, 0));
    rep(i, 1, n + 1) {
        rep(j, 1, m + 1) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    vi lcs;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            lcs.pb(a[i - 1]);
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(all(lcs));

    cout << sz(lcs) << '\n';
    rep(k, 0, sz(lcs)) cout << lcs[k] << (k + 1 == sz(lcs) ? '\n' : ' ');
    if (lcs.empty()) cout << '\n';
    return 0;
}