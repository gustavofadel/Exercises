#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int MAXN = 200005;
const int LOG = 19;

int up[LOG][MAXN], depth[MAXN];

int getLCA(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int d = depth[a] - depth[b];
    rep(k, 0, LOG) {
        if (d & (1 << k)) a = up[k][a];
    }
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][a] != up[k][b]) {
            a = up[k][a];
            b = up[k][b];
        }
    }
    return up[0][a];
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(i, 2, n + 1) {
        int boss;
        cin >> boss;
        up[0][i] = boss;
        depth[i] = depth[boss] + 1;
    }

    rep(k, 1, LOG) {
        rep(i, 1, n + 1) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << getLCA(a, b) << '\n';
    }

    return 0;
}