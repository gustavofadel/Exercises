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
    int size;
    vector<Node> tree;

    SegTree(const vll &a) {
        size = 1;
        while (size < (int)a.size()) size <<= 1;
        tree.assign(2 * size, {0, 0, 0, 0});
        rep(i, 0, (int)a.size()) tree[size + i] = makeNode(a[i]);
        for (int i = size - 1; i > 0; --i) {
            tree[i] = mergeNode(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    void update(int p, ll val) {
        p += size;
        tree[p] = makeNode(val);
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = mergeNode(tree[p << 1], tree[p << 1 | 1]);
        }
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vll a(n);
    rep(i, 0, n) cin >> a[i];

    SegTree seg(a);

    while (m--) {
        int k;
        ll x;
        cin >> k >> x;
        seg.update(k - 1, x);
        cout << seg.tree[1].best << '\n';
    }

    return 0;
}