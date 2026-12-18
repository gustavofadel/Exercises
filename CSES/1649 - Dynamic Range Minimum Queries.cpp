#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct SegTree {
    int n;
    vi tree;

    SegTree(int n) : n(n), tree(2 * n, INT_MAX) {}

    void build(const vi &a) {
        rep(i, 0, n) tree[n + i] = a[i];
        for (int i = n - 1; i > 0; --i) {
            tree[i] = min(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    void update(int p, int val) {
        p += n;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = min(tree[p << 1], tree[p << 1 | 1]);
        }
    }

    int query(int l, int r) {
        int res = INT_MAX;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, tree[l++]);
            if (!(r & 1)) res = min(res, tree[r--]);
        }
        return res;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi a(n);
    rep(i, 0, n) cin >> a[i];

    SegTree seg(n);
    seg.build(a);

    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            seg.update(x - 1, y);
        } else {
            cout << seg.query(x - 1, y - 1) << '\n';
        }
    }

    return 0;
}