#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int MAXT = 1000000;
const int LOG = 19;

int up[LOG][MAXT + 2];

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(t, 0, MAXT + 2) up[0][t] = MAXT + 1;

    rep(i, 0, n) {
        int a, b;
        cin >> a >> b;
        up[0][a] = min(up[0][a], b);
    }

    for (int t = MAXT; t >= 1; --t) {
        up[0][t] = min(up[0][t], up[0][t + 1]);
    }

    rep(k, 1, LOG) {
        rep(t, 1, MAXT + 2) {
            up[k][t] = up[k - 1][up[k - 1][t]];
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        int cur = a, ans = 0;
        for (int k = LOG - 1; k >= 0; --k) {
            if (up[k][cur] <= b) {
                cur = up[k][cur];
                ans += (1 << k);
            }
        }
        cout << ans << '\n';
    }

    return 0;
}