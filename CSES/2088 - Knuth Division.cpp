#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

constexpr ll INF = 4000000000000000000LL;

int main() {
    fastio;
    int n;
    cin >> n;

    vll pref(n + 1, 0);
    rep(i, 0, n) {
        ll x;
        cin >> x;
        pref[i + 1] = pref[i] + x;
    }

    vll dp(size_t(n) * n, 0);
    vector<uint16_t> opt(size_t(n) * n, 0);
    rep(i, 0, n) opt[size_t(i) * n + i] = uint16_t(i);

    rep(len, 2, n + 1) {
        rep(l, 0, n - len + 1) {
            int r = l + len - 1;
            int lo = opt[size_t(l) * n + (r - 1)];
            int hi = min(r - 1, int(opt[size_t(l + 1) * n + r]));
            ll best = INF;
            int bestK = lo;
            ll segSum = pref[r + 1] - pref[l];
            rep(k, lo, hi + 1) {
                ll cand = dp[size_t(l) * n + k] + dp[size_t(k + 1) * n + r] + segSum;
                if (cand < best) {
                    best = cand;
                    bestK = k;
                }
            }
            dp[size_t(l) * n + r] = best;
            opt[size_t(l) * n + r] = uint16_t(bestK);
        }
    }

    cout << dp[n - 1] << '\n';
    return 0;
}
