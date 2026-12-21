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

constexpr int MOD = 1000000007;

inline void add_mod(int &a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
}

int main() {
    fastio;
    int n, x;
    cin >> n >> x;
    vi t(n);
    rep(i, 0, n) cin >> t[i];
    sort(all(t));

    int max_open = n / 2 + 1;
    vector<vi> dp(max_open + 1, vi(x + 1, 0));
    vector<vi> ndp(max_open + 1, vi(x + 1, 0));
    dp[0][0] = 1;

    rep(i, 0, n) {
        int diff = (i == 0) ? 0 : (t[i] - t[i - 1]);
        int cur_max = min(i, n - i);
        int next_max = min(i + 1, n - i - 1);
        rep(j, 0, next_max + 1) fill(all(ndp[j]), 0);

        rep(j, 0, cur_max + 1) {
            int add_p = j * diff;
            if (add_p > x) continue;
            int max_p = x - add_p;
            rep(p, 0, max_p + 1) {
                int ways = dp[j][p];
                if (!ways) continue;
                int np = p + add_p;
                if (j <= next_max) {
                    add_mod(ndp[j][np], (int)((ll)ways * (j + 1) % MOD));
                }
                if (j + 1 <= next_max) {
                    add_mod(ndp[j + 1][np], ways);
                }
                if (j > 0 && j - 1 <= next_max) {
                    add_mod(ndp[j - 1][np], (int)((ll)ways * j % MOD));
                }
            }
        }
        dp.swap(ndp);
    }

    int ans = 0;
    rep(p, 0, x + 1) add_mod(ans, dp[0][p]);
    cout << ans << '\n';
    return 0;
}
