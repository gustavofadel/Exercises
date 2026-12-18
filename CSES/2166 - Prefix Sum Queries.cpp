#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct Node {
    ll sum, pref;
};

Node mergeNode(const Node &a, const Node &b) {
    return {a.sum + b.sum, max(a.pref, a.sum + b.pref)};
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(int n) : n(n), tree(2 * n, {0, 0}) {}

    void build(const vll &a) {
        rep(i, 0, n) tree[n + i] = {a[i], max(0LL, a[i])};
        for (int i = n - 1; i > 0; --i) {
            tree[i] = mergeNode(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    void update(int p, ll val) {
        p += n;
        tree[p] = {val, max(0LL, val)};
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = mergeNode(tree[p << 1], tree[p << 1 | 1]);
        }
    }

    ll query(int l, int r) {
        Node resL = {0, 0}, resR = {0, 0};
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) resL = mergeNode(resL, tree[l++]);
            if (!(r & 1)) resR = mergeNode(tree[r--], resR);
        }
        return mergeNode(resL, resR).pref;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll a(n);
    rep(i, 0, n) cin >> a[i];

    SegTree seg(n);
    seg.build(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            ll u;
            cin >> k >> u;
            seg.update(k - 1, u);
        } else {
            int a, b;
            cin >> a >> b;
            cout << seg.query(a - 1, b - 1) << '\n';
        }
    }

    return 0;
}