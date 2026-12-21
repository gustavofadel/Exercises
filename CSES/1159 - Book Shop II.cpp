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

int main() {
    fastio;
    int n, x;
    cin >> n >> x;
    vi h(n), s(n), k(n);
    rep(i, 0, n) cin >> h[i];
    rep(i, 0, n) cin >> s[i];
    rep(i, 0, n) cin >> k[i];

    vi dp(x + 1, 0);
    rep(i, 0, n) {
        int rem = min(k[i], x / h[i]);
        int p = 1;
        while (rem > 0) {
            int take = min(p, rem);
            int w = take * h[i];
            int v = take * s[i];
            per(j, x, w) {
                dp[j] = max(dp[j], dp[j - w] + v);
            }
            rem -= take;
            p <<= 1;
        }
    }
    cout << dp[x] << '\n';
    return 0;
}
