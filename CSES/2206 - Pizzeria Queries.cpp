#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

const ll INF = 4e18;

struct SegTree {
    int n;
    vll tree;

    SegTree(int n) : n(n), tree(2 * n, INF) {}

    void update(int p, ll val) {
        p += n;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = min(tree[p << 1], tree[p << 1 | 1]);
        }
    }

    ll query(int l, int r) {
        ll res = INF;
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

    SegTree segLeft(n), segRight(n);
    rep(i, 1, n + 1) {
        ll p;
        cin >> p;
        segLeft.update(i - 1, p - i);
        segRight.update(i - 1, p + i);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            ll x;
            cin >> k >> x;
            segLeft.update(k - 1, x - k);
            segRight.update(k - 1, x + k);
        } else {
            int k;
            cin >> k;
            ll leftBest = segLeft.query(0, k - 1) + k;
            ll rightBest = segRight.query(k - 1, n - 1) - k;
            cout << min(leftBest, rightBest) << '\n';
        }
    }

    return 0;
}