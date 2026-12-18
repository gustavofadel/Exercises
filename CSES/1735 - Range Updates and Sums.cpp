#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct SegTree {
    int n;
    vll sum, lazyAdd, lazySet;

    SegTree(const vll &a) : n((int)a.size()), sum(4 * n, 0), lazyAdd(4 * n, 0), lazySet(4 * n, 0) {
        build(1, 0, n - 1, a);
    }

    void build(int node, int l, int r, const vll &a) {
        if (l == r) {
            sum[node] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }

    void applySet(int node, int l, int r, ll val) {
        sum[node] = val * (r - l + 1);
        lazySet[node] = val;
        lazyAdd[node] = 0;
    }

    void applyAdd(int node, int l, int r, ll val) {
        sum[node] += val * (r - l + 1);
        if (lazySet[node] != 0) lazySet[node] += val;
        else lazyAdd[node] += val;
    }

    void push(int node, int l, int r) {
        int mid = (l + r) >> 1;
        if (lazySet[node] != 0) {
            applySet(node << 1, l, mid, lazySet[node]);
            applySet(node << 1 | 1, mid + 1, r, lazySet[node]);
            lazySet[node] = 0;
        }
        if (lazyAdd[node] != 0) {
            applyAdd(node << 1, l, mid, lazyAdd[node]);
            applyAdd(node << 1 | 1, mid + 1, r, lazyAdd[node]);
            lazyAdd[node] = 0;
        }
    }

    void rangeAdd(int node, int l, int r, int ql, int qr, ll val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            applyAdd(node, l, r, val);
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        rangeAdd(node << 1, l, mid, ql, qr, val);
        rangeAdd(node << 1 | 1, mid + 1, r, ql, qr, val);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }

    void rangeSet(int node, int l, int r, int ql, int qr, ll val) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            applySet(node, l, r, val);
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        rangeSet(node << 1, l, mid, ql, qr, val);
        rangeSet(node << 1 | 1, mid + 1, r, ql, qr, val);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }

    ll query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        return query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr);
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll t(n);
    rep(i, 0, n) cin >> t[i];

    SegTree seg(t);

    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;
        if (type == 1) {
            ll x;
            cin >> x;
            seg.rangeAdd(1, 0, n - 1, a - 1, b - 1, x);
        } else if (type == 2) {
            ll x;
            cin >> x;
            seg.rangeSet(1, 0, n - 1, a - 1, b - 1, x);
        } else {
            cout << seg.query(1, 0, n - 1, a - 1, b - 1) << '\n';
        }
    }

    return 0;
}