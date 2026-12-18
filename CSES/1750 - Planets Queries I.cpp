#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int MAXN = 200005;
const int LOG = 30;

int up[LOG][MAXN];

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(i, 1, n + 1) cin >> up[0][i];

    rep(b, 1, LOG) {
        rep(i, 1, n + 1) {
            up[b][i] = up[b - 1][up[b - 1][i]];
        }
    }

    while (q--) {
        int x, k;
        cin >> x >> k;
        rep(b, 0, LOG) {
            if (k & (1 << b)) x = up[b][x];
        }
        cout << x << '\n';
    }

    return 0;
}