#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ld = long double;

const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

int main() {
    fastio;
    int k;
    cin >> k;

    ld emptyProb[8][8];
    rep(r, 0, 8) rep(c, 0, 8) emptyProb[r][c] = 1.0L;

    rep(sr, 0, 8) {
        rep(sc, 0, 8) {
            ld dp[8][8] = {}, ndp[8][8] = {};
            dp[sr][sc] = 1.0L;

            rep(step, 0, k) {
                memset(ndp, 0, sizeof(ndp));
                rep(r, 0, 8) {
                    rep(c, 0, 8) {
                        if (dp[r][c] == 0.0L) continue;
                        int deg = 0;
                        rep(d, 0, 4) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) deg++;
                        }
                        ld share = dp[r][c] / deg;
                        rep(d, 0, 4) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) ndp[nr][nc] += share;
                        }
                    }
                }
                memcpy(dp, ndp, sizeof(dp));
            }

            rep(r, 0, 8) rep(c, 0, 8) emptyProb[r][c] *= (1.0L - dp[r][c]);
        }
    }

    ld ans = 0.0L;
    rep(r, 0, 8) rep(c, 0, 8) ans += emptyProb[r][c];

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}