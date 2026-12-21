#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    if (n <= 3) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    if (n == 4) {
        int g[4][4] = {
            {3, 1, 2, 1},
            {4, 3, 3, 4},
            {4, 3, 2, 4},
            {1, 1, 2, 2}
        };
        rep(i, 0, 4) {
            rep(j, 0, 4) {
                if (j) cout << ' ';
                cout << g[i][j];
            }
            cout << '\n';
        }
        return 0;
    }

    vector<vi> g(n, vi(n));
    rep(i, 0, n) rep(j, 0, n) g[i][j] = i + 1;
    rep(j, 1, n) swap(g[0][j], g[j][0]);

    int k = n / 2;
    if (n % 2 == 1) {
        swap(g[k + 1][0], g[k + 1][k]);
    } else {
        swap(g[0][k + 2], g[k + 1][k + 2]);
    }

    rep(i, 0, n) {
        rep(j, 0, n) {
            if (j) cout << ' ';
            cout << g[i][j];
        }
        cout << '\n';
    }
    return 0;
}
