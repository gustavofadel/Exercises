#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct Node {
    ll sum, pref, suff, best;
};

Node makeNode(ll x) {
    ll pos = max(0LL, x);
    return {x, pos, pos, pos};
}

Node mergeNode(const Node &a, const Node &b) {
    return {
        a.sum + b.sum,
        max(a.pref, a.sum + b.pref),
        max(b.suff, b.sum + a.suff),
        max({a.best, b.best, a.suff + b.pref})
    };
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(const vll &a) : n((int)a.size()), tree(2 * n, {0, 0, 0, 0}) {
        rep(i, 0, n) tree[n + i] = makeNode(a[i]);
        for (int i = n - 1; i > 0; --i) {
            tree[i] = mergeNode(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    ll query(int l, int r) {
        Node resL = {0, 0, 0, 0}, resR = {0, 0, 0, 0};
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) resL = mergeNode(resL, tree[l++]);
            if (!(r & 1)) resR = mergeNode(tree[r--], resR);
        }
        return mergeNode(resL, resR).best;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll a(n);
    rep(i, 0, n) cin >> a[i];

    SegTree seg(a);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << seg.query(l - 1, r - 1) << '\n';
    }

    return 0;
}