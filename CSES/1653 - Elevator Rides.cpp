#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using pli = pair<int, ll>;

int main() {
    fastio;
    int n;
    ll x;
    cin >> n >> x;

    vector<ll> w(n);
    rep(i, 0, n) cin >> w[i];

    int totalMasks = 1 << n;
    vector<pli> dp(totalMasks, {n + 1, 0});
    dp[0] = {1, 0};

    rep(mask, 1, totalMasks) {
        rep(i, 0, n) {
            if (mask & (1 << i)) {
                auto [rides, weight] = dp[mask ^ (1 << i)];
                pli cand;
                if (weight + w[i] <= x) {
                    cand = {rides, weight + w[i]};
                } else {
                    cand = {rides + 1, w[i]};
                }
                if (cand < dp[mask]) dp[mask] = cand;
            }
        }
    }

    cout << dp[totalMasks - 1].first << '\n';
    return 0;
}