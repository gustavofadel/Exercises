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

static constexpr uint16_t INF = 4000;
static uint16_t dp[2][3005][32];

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vector<string> grid(n);
    rep(i, 0, n) {
        cin >> grid[i];
    }

    rep(j, 0, n + 1) {
        rep(c, 0, k) {
            dp[0][j][c] = INF;
            dp[1][j][c] = INF;
        }
    }

    ll ans = 0;
    per(i, n - 1, 0) {
        int cur = i & 1;
        int nxt = cur ^ 1;
        rep(c, 0, k) {
            dp[cur][n][c] = INF;
        }
        per(j, n - 1, 0) {
            uint16_t *a = dp[cur][j];
            const uint16_t *b = dp[nxt][j];
            const uint16_t *d = dp[cur][j + 1];
            const uint16_t *e = dp[nxt][j + 1];
            rep(c, 0, k) {
                uint16_t m = b[c] < d[c] ? b[c] : d[c];
                if (e[c] < m) m = e[c];
                a[c] = (uint16_t)(m + 1);
            }
            a[grid[i][j] - 'A'] = 1;
            uint16_t mx = 0;
            rep(c, 0, k) {
                if (a[c] > mx) mx = a[c];
            }
            int maxSide = min(n - i, n - j);
            if ((int)mx <= maxSide) {
                ans += maxSide - (int)mx + 1;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
