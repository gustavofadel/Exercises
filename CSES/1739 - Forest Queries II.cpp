#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct BIT2D {
    int n;
    vector<vi> tree;

    BIT2D(int n) : n(n), tree(n + 1, vi(n + 1, 0)) {}

    void add(int y, int x, int v) {
        for (int i = y; i <= n; i += i & -i) {
            for (int j = x; j <= n; j += j & -j) {
                tree[i][j] += v;
            }
        }
    }

    int query(int y, int x) {
        int s = 0;
        for (int i = y; i > 0; i -= i & -i) {
            for (int j = x; j > 0; j -= j & -j) {
                s += tree[i][j];
            }
        }
        return s;
    }

    int rectQuery(int y1, int x1, int y2, int x2) {
        return query(y2, x2) - query(y1 - 1, x2) - query(y2, x1 - 1) + query(y1 - 1, x1 - 1);
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vector<vi> grid(n + 1, vi(n + 1, 0));
    BIT2D bit(n);

    rep(i, 1, n + 1) {
        string row;
        cin >> row;
        rep(j, 1, n + 1) {
            if (row[j - 1] == '*') {
                grid[i][j] = 1;
                bit.add(i, j, 1);
            }
        }
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int y, x;
            cin >> y >> x;
            int delta = grid[y][x] ? -1 : 1;
            grid[y][x] ^= 1;
            bit.add(y, x, delta);
        } else {
            int y1, x1, y2, x2;
            cin >> y1 >> x1 >> y2 >> x2;
            cout << bit.rectQuery(y1, x1, y2, x2) << '\n';
        }
    }

    return 0;
}