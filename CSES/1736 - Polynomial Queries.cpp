#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct SegTree {
    int n;
    vll sum, lazyA, lazyD;

    SegTree(const vll &a) : n((int)a.size()), sum(4 * n, 0), lazyA(4 * n, 0), lazyD(4 * n, 0) {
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

    void apply(int node, int l, int r, ll a, ll d) {
        ll len = r - l + 1;
        sum[node] += a * len + d * (len * (len - 1) / 2);
        lazyA[node] += a;
        lazyD[node] += d;
    }

    void push(int node, int l, int r) {
        if (lazyA[node] == 0 && lazyD[node] == 0) return;
        int mid = (l + r) >> 1;
        ll leftLen = mid - l + 1;
        apply(node << 1, l, mid, lazyA[node], lazyD[node]);
        apply(node << 1 | 1, mid + 1, r, lazyA[node] + lazyD[node] * leftLen, lazyD[node]);
        lazyA[node] = 0;
        lazyD[node] = 0;
    }

    void update(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(node, l, r, l - ql + 1, 1);
            return;
        }
        push(node, l, r);
        int mid = (l + r) >> 1;
        update(node << 1, l, mid, ql, qr);
        update(node << 1 | 1, mid + 1, r, ql, qr);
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
            seg.update(1, 0, n - 1, a - 1, b - 1);
        } else {
            cout << seg.query(1, 0, n - 1, a - 1, b - 1) << '\n';
        }
    }

    return 0;
}