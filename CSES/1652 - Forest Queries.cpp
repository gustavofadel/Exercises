#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vector<vi> pref(n + 1, vi(n + 1, 0));
    rep(i, 1, n + 1) {
        string row;
        cin >> row;
        rep(j, 1, n + 1) {
            int tree = (row[j - 1] == '*' ? 1 : 0);
            pref[i][j] = pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1] + tree;
        }
    }

    while (q--) {
        int y1, x1, y2, x2;
        cin >> y1 >> x1 >> y2 >> x2;
        cout << pref[y2][x2] - pref[y1 - 1][x2] - pref[y2][x1 - 1] + pref[y1 - 1][x1 - 1] << '\n';
    }

    return 0;
}