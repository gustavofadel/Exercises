#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

const int MOD = 1e9 + 7;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    int totalMasks = 1 << n;
    vi dp(totalMasks, 0), ndp(totalMasks, 0);
    dp[0] = 1;

    rep(col, 0, m) {
        rep(row, 0, n) {
            fill(ndp.begin(), ndp.end(), 0);
            rep(mask, 0, totalMasks) {
                int ways = dp[mask];
                if (!ways) continue;
                if (mask & (1 << row)) {
                    int nmask = mask ^ (1 << row);
                    ndp[nmask] += ways;
                    if (ndp[nmask] >= MOD) ndp[nmask] -= MOD;
                } else {
                    int hmask = mask | (1 << row);
                    ndp[hmask] += ways;
                    if (ndp[hmask] >= MOD) ndp[hmask] -= MOD;

                    if (row + 1 < n && !(mask & (1 << (row + 1)))) {
                        int vmask = mask | (1 << (row + 1));
                        ndp[vmask] += ways;
                        if (ndp[vmask] >= MOD) ndp[vmask] -= MOD;
                    }
                }
            }
            dp.swap(ndp);
        }
    }

    cout << dp[0] << '\n';
    return 0;
}